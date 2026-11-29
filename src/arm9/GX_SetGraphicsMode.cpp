//cpp
// decomp: module=unk_autoload_0 addr=0x023363a4 name=GX_SetGraphicsMode
#pragma thumb on
#include "include/gx_state.h"

extern "C" void GX_SetGraphicsMode(u32 dispMode, u32 bgMode, u32 bg0As3d)
{
    u32 cnt = REG32(REG_DISPCNT);

    G_023c1910.dispMode = (u16)dispMode;
    if (!G_0236a178.isDispOn) {
        dispMode = 0;
    }
    REG32(REG_DISPCNT) = (cnt & 0xFFF0FFF0) | (dispMode << DISPCNT_MODE_SHIFT) | bgMode | (bg0As3d << 3);
    if (G_023c1910.dispMode == 0) {
        G_0236a178.isDispOn = FALSE;
    }
}
