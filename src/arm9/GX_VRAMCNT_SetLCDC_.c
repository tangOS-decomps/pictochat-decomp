// decomp: module=unk_autoload_0 addr=0x02336d70 name=GX_VRAMCNT_SetLCDC_
#pragma thumb on
#include "include/gx_state.h"
#include "include/nitro/gx/gx_vramcnt.h"

#define VRAMCNT_LCDC 0x80

void GX_VRAMCNT_SetLCDC_(int lcdc)
{
    if (lcdc & 0x001) REG8(0x04000240) = VRAMCNT_LCDC;
    if (lcdc & 0x002) REG8(0x04000241) = VRAMCNT_LCDC;
    if (lcdc & 0x004) REG8(0x04000242) = VRAMCNT_LCDC;
    if (lcdc & 0x008) REG8(0x04000243) = VRAMCNT_LCDC;
    if (lcdc & 0x010) REG8(0x04000244) = VRAMCNT_LCDC;
    if (lcdc & 0x020) REG8(0x04000245) = VRAMCNT_LCDC;
    if (lcdc & 0x040) REG8(0x04000246) = VRAMCNT_LCDC;
    if (lcdc & 0x080) REG8(0x04000248) = VRAMCNT_LCDC;
    if (lcdc & 0x100) REG8(0x04000249) = VRAMCNT_LCDC;
}
