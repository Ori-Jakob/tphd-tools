#!/usr/bin/env python3
"""Derives the v82 Cemu graphics pack from the v81 one.

The v82 executable is the v81 code with one instruction removed somewhere
between 0x02A67D1C and 0x02AA55BC, so every address from 0x02AA0000 on is 4
bytes lower. Nothing in the pack's code depends on that, only the addresses it
patches and the labels it defines. This copies patch_tphd_tools.asm, moves
those addresses, and swaps the module checksum for the v82 executable's.

    make_pack_v82.py <path to the v82 Zelda.rpx>

The checksum is Cemu's own (RPLLoader_BeginCemuhookCRC, what moduleMatches
compares), computed here from the RPX. Every site is also checked against the
executable before anything is written.
"""
import os
import re
import struct
import sys
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HOOKS = os.path.join(ROOT, 'src', 'app', 'code_hooks.cpp')
SRC = os.path.join(ROOT, 'Cemu', 'graphicspack', 'patch_tphd_tools.asm')
DST = os.path.join(ROOT, 'Cemu', 'graphicspack', 'patch_tphd_tools_v82.asm')

SHIFT_FROM = 0x02AA0000
SHIFT = -4
SHF_COMPRESSED = 0x08000000
SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS = 2, 3, 8


def shifted(addr):
    return addr + SHIFT if addr >= SHIFT_FROM else addr


class Rpx:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        d = self.data
        if d[:4] != b'\x7fELF':
            raise SystemExit('%s is not an RPX' % path)
        shoff = struct.unpack_from('>I', d, 0x20)[0]
        entsize, count, self.name_index = struct.unpack_from('>HHH', d, 0x2E)
        self.sections = []
        for i in range(count):
            f = struct.unpack_from('>10I', d, shoff + i * entsize)
            self.sections.append(dict(name=f[0], type=f[1], flags=f[2], addr=f[3],
                                      off=f[4], size=f[5], align=f[8]))
        for s in self.sections:
            s['body'] = self.body(s)

    def body(self, s):
        if s['type'] == SHT_NOBITS:
            return None
        raw = self.data[s['off']:s['off'] + s['size']]
        return zlib.decompress(raw[4:]) if s['flags'] & SHF_COMPRESSED else raw

    def raw_size(self, s):
        return s['size'] if s['body'] is None else len(s['body'])

    def word(self, addr):
        for s in self.sections:
            body = s['body']
            if body and s['addr'] and s['addr'] < 0xC0000000 and \
                    s['addr'] <= addr < s['addr'] + len(body):
                return struct.unpack_from('>I', body, addr - s['addr'])[0]
        raise SystemExit('address %08X is not in the executable' % addr)

    def cemu_checksum(self):
        sym = strtab = -1
        for i, s in enumerate(self.sections):
            if s['type'] == SHT_SYMTAB:
                sym = i
            if s['type'] == SHT_STRTAB and i != self.name_index and strtab == -1:
                strtab = i
        le = lambda v: struct.pack('<I', v & 0xFFFFFFFF)
        crc = zlib.crc32(b'\x7fRPX', 0)
        for v in (len(self.sections), sym, strtab, self.name_index):
            crc = zlib.crc32(struct.pack('<i', v), crc)
        for s in self.sections:
            size = self.raw_size(s)
            for v in (s['name'], s['type'], s['flags'], s['addr'], size, s['align']):
                crc = zlib.crc32(le(v), crc)
            if s['body'] is not None and size > 0:
                crc = zlib.crc32(s['body'], crc)
        return crc


def load_sites():
    src = open(HOOKS).read()
    body = src[src.index('static const Site kSites[] = {'):]
    body = body[:body.index('};')]
    pattern = (r'\{\s*"(\w+)",\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*\w+,\s*\w+'
               r'(?:,\s*0x([0-9A-Fa-f]+)u)?\s*\}')
    sites = []
    for line in body.splitlines():
        m = re.search(pattern, line)
        if m:
            expected = int(m.group(4) or m.group(3), 16)
            sites.append((m.group(1), shifted(int(m.group(2), 16)), expected))
    return sites


def check(rpx, sites, patched):
    bad = 0
    for name, addr, expected in sites:
        live = rpx.word(addr)
        if live != expected:
            print('  %s: %08X holds %08X, expected %08X' % (name, addr, live, expected))
            bad += 1
        if addr not in patched:
            print('  %s: %08X is not patched by the pack' % (name, addr))
            bad += 1
    return bad


def check_calls(rpx, calls):
    """Every call site of one hook has to reach the same function."""
    bad = 0
    for hook, addrs in calls.items():
        targets = set()
        for a in addrs:
            w = rpx.word(a)
            if w >> 26 != 18:
                print('  %s: %08X is not a branch (%08X)' % (hook, a, w))
                bad += 1
                continue
            li = w & 0x03FFFFFC
            if li & 0x02000000:
                li -= 0x04000000
            targets.add((a + li) & 0xFFFFFFFF)
        if len(targets) > 1:
            print('  %s: sites call different functions %s' %
                  (hook, sorted('%08X' % t for t in targets)))
            bad += 1
    return bad


def main():
    if len(sys.argv) != 2:
        raise SystemExit('usage: make_pack_v82.py <path to the v82 Zelda.rpx>')
    rpx = Rpx(sys.argv[1])
    crc = rpx.cemu_checksum()

    out, patched, calls = [], set(), {}
    for line in open(SRC).read().replace('\r\n', '\n').split('\n'):
        m = re.match(r'^0x([0-9A-Fa-f]{8})( = .*)$', line)
        if m:
            addr = shifted(int(m.group(1), 16))
            line = '0x%08X%s' % (addr, m.group(2))
            hook = re.match(r'^\s*= (?:bla|b)\s+(\w+)$', m.group(2))
            if hook:
                patched.add(addr)
                if hook.group(1) in ('copy_hook', 'context_hook', 'vpad_read_hook',
                                     'kpad_read_hook'):
                    calls.setdefault(hook.group(1), []).append(addr)
        elif line.startswith('[TPHDv81]'):
            line = '[TPHDv82]'
        elif line.startswith('moduleMatches'):
            line = 'moduleMatches = 0x%08X' % crc
        out.append(line)

    print('checking %d sites against %s' % (len(load_sites()), os.path.basename(sys.argv[1])))
    bad = check(rpx, load_sites(), patched) + check_calls(rpx, calls)
    if rpx.word(0x02BEF834) != 0x3D401029:
        print('  counter_hook: 02BEF834 does not hold lis r10, 0x1029')
        bad += 1
    if bad:
        raise SystemExit('%d problem(s), %s not written' % (bad, os.path.basename(DST)))

    open(DST, 'w', newline='\n').write('\n'.join(out))
    print('wrote %s, moduleMatches = 0x%08X' % (os.path.relpath(DST, ROOT), crc))


if __name__ == '__main__':
    main()
