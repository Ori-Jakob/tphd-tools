#include "libtphd/reloc.h"

extern "C" {
uint32_t g_tphdGameDataDelta = 0;
uint32_t g_tphdGameTextShift = 0;

void TphdSetGameDataDelta(uint32_t delta)
{
    g_tphdGameDataDelta = delta;
}

void TphdSetGameTextShift(uint32_t shift)
{
    g_tphdGameTextShift = shift;
}
}
