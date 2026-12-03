#include "app/game_version.h"

#include "core/logger.h"

#include "libtphd/reloc.h"

extern "C" {
// Read by tphdAlwaysFairyRevivalHook in cheat_difficulty_hooks.s
uint32_t g_tphdFairyRevivalTarget = 0x02AA6460u;
}

namespace App {
namespace GameVersion {
namespace {
Id s_current = UNKNOWN;

struct Probe {
    uint32_t addr;   // link-time address
    uint32_t word;   // what the executable holds there
    uint32_t mask;   // bits of the word that count
};

// The loader relocates the data segment when it moves it, and that rewrites
// the immediates of instructions that load a data address: lis r10, 0x1029 in
// the file is lis r10, 0x1079 with a data delta of 0x00502800. A probe on such
// an instruction only keeps the opcode and the register.
const uint32_t kExact = 0xFFFFFFFFu;
const uint32_t kLisR10 = 0xFFFF0000u;

// Words that tell the builds apart. All of them are in code the v82 update
// moved or re-encoded, and none is touched by relocation apart from the lis.
//   0x02BEF8xx  lis r10, <data> at the head of cCt_Counter, and v82's cmpwi
//   0x02AC63xx  the instruction timerFreeze replaces
//   0x0203152C  the bl in front of fairy revival, whose displacement changed
//               because the callee moved
const Probe kV81[] = {
    { 0x02BEF838u, 0x3D400000u, kLisR10 },
    { 0x02AC6388u, 0x907D0118u, kExact },
    { 0x0203152Cu, 0x48A74F35u, kExact },
};
const Probe kV82[] = {
    { 0x02BEF834u, 0x3D400000u, kLisR10 },
    { 0x02BEF838u, 0x2C030001u, kExact },
    { 0x02AC6384u, 0x907D0118u, kExact },
    { 0x0203152Cu, 0x48A74F31u, kExact },
};

uint32_t liveWord(uint32_t textDelta, uint32_t linkAddr)
{
    return *(const volatile uint32_t*)(uintptr_t)(linkAddr + textDelta);
}

template <uint32_t N>
bool matches(uint32_t textDelta, const Probe (&probes)[N])
{
    for (uint32_t i = 0; i < N; ++i)
        if ((liveWord(textDelta, probes[i].addr) & probes[i].mask) != probes[i].word)
            return false;
    return true;
}

void apply(Id id)
{
    s_current = id;
    const uint32_t shift = id == V82 ? (uint32_t)-4 : 0u;
    TphdSetGameTextShift(shift);
    g_tphdFairyRevivalTarget = TPHD_TEXT(0x02AA6460u);
}
}

const char* Name(Id id)
{
    switch (id) {
    case V81: return "v81";
    case V82: return "v82";
    default:  return "unknown";
    }
}

Id Current() { return s_current; }

Id Detect(const RplHost* host)
{
    apply(UNKNOWN);
    if (!host)
        return UNKNOWN;

    const uint32_t delta = host->textDelta(host);
    if (matches(delta, kV81)) {
        apply(V81);
    } else if (matches(delta, kV82)) {
        apply(V82);
    } else {
        Logger::LogError("[version] this executable is neither v81 nor v82 (text delta %08X)",
                         (unsigned)delta);
        Logger::LogError("[version] cCt_Counter: %08X holds %08X, %08X holds %08X",
                         0x02BEF834u, (unsigned)liveWord(delta, 0x02BEF834u),
                         0x02BEF838u, (unsigned)liveWord(delta, 0x02BEF838u));
        Logger::LogError("[version] timerFreeze: %08X holds %08X, %08X holds %08X",
                         0x02AC6384u, (unsigned)liveWord(delta, 0x02AC6384u),
                         0x02AC6388u, (unsigned)liveWord(delta, 0x02AC6388u));
        return UNKNOWN;
    }
    Logger::Log("[version] game executable is %s, code shift %d", Name(s_current),
                (int)g_tphdGameTextShift);
    return s_current;
}
}
}
