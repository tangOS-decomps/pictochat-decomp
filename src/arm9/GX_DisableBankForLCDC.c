// Turns off every VRAM bank currently mapped to LCDC and returns them.

#pragma thumb on
#include "include/gx_state.h"
#include "include/nitro/gx/gx_vramcnt.h"

u32 GX_DisableBankForLCDC(void)
{
    return GX_DisableBankForX_(&G_023c1914.lcdc);
}
