#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t g_tphdGameDataDelta;

void TphdSetGameDataDelta(uint32_t delta);

// Game code moved between executable versions. The v82 executable is the v81
// one with a single instruction (4 bytes) removed somewhere between 0x02A67D1C
// and 0x02AA55BC, so everything from the gap on is 4 bytes lower. Nothing the
// tools address lies inside the gap. Code below TPHD_TEXT_SHIFT_FROM never
// moves. The shift is 0 on v81 and (uint32_t)-4 on v82.
#define TPHD_TEXT_SHIFT_FROM 0x02AA0000u

extern uint32_t g_tphdGameTextShift;

void TphdSetGameTextShift(uint32_t shift);

static inline uint32_t TphdText(uint32_t linkAddress)
{
    return linkAddress >= TPHD_TEXT_SHIFT_FROM ? linkAddress + g_tphdGameTextShift
                                               : linkAddress;
}

#ifdef __cplusplus
}
#endif

#define TPHD_DATA(linkAddress) ((linkAddress) + g_tphdGameDataDelta)
#define TPHD_TEXT(linkAddress) TphdText(linkAddress)
