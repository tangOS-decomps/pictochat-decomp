//cpp
// decomp: module=unk_autoload_0 addr=0x0233702c name=GX_SetBankForLCDC
// Adds the given VRAM banks to the LCDC mapping.

#pragma thumb on
#include "include/gx_state.h"

extern "C" void GX_VRAMCNT_SetLCDC_(int banks);

extern "C" void GX_SetBankForLCDC(int lcdc)
{
    G_023c1914.lcdc |= lcdc;
    GX_VRAMCNT_SetLCDC_(lcdc);
}
