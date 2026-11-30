// decomp: module=unk_autoload_0 addr=0x023371a4 name=GX_InitGXState
#pragma thumb on
#include "include/gx_state.h"
#include "include/nitro/gx/gx.h"

void GX_InitGXState(void)
{
    G_023c1914.lcdc = 0;
    G_023c1914.bg = 0;
    G_023c1914.obj = 0;
    G_023c1914.arm7 = 0;
    G_023c1914.tex = 0;
    G_023c1914.texPltt = 0;
    G_023c1914.clrImg = 0;
    G_023c1914.bgExtPltt = 0;
    G_023c1914.objExtPltt = 0;
    G_023c1914.subBg = 0;
    G_023c1914.subObj = 0;
    G_023c1914.subBgExtPltt = 0;
    G_023c1914.subObjExtPltt = 0;

    REG32(REG_VRAMCNT) = 0;
    REG8(REG_VRAMCNT + 4) = 0;
    REG8(REG_VRAMCNT + 5) = 0;
    REG8(REG_VRAMCNT + 6) = 0;
    REG16(REG_VRAMCNT + 8) = 0;
}
