//cpp
// decomp: module=unk_autoload_0 addr=0x02336368 name=GX_DispOn
#pragma thumb on
#include "include/gx_state.h"

extern "C" void GX_DispOn(void)
{
    G_0236a178.isDispOn = TRUE;
    if (G_023c1910.dispMode != 0) {
        REG32(REG_DISPCNT) = (REG32(REG_DISPCNT) & ~DISPCNT_MODE_MASK) | (G_023c1910.dispMode << DISPCNT_MODE_SHIFT);
    } else {
        REG32(REG_DISPCNT) = REG32(REG_DISPCNT) | 0x10000;
    }
}
