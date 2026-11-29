//cpp
// decomp: module=unk_autoload_0 addr=0x02337194 name=GX_DisableBankForLCDC
// Turns off every VRAM bank currently mapped to LCDC and returns them.

#pragma thumb on
#include "include/gx_state.h"

extern "C" u32 GX_DisableBankForX_(u16 *banks);

extern "C" u32 GX_DisableBankForLCDC(void)
{
    return GX_DisableBankForX_(&G_023c1914.lcdc);
}
