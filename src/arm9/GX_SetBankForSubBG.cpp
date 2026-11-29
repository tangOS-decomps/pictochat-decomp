//cpp
// decomp: module=unk_autoload_0 addr=0x02337040 name=GX_SetBankForSubBG
#pragma thumb on
#include "include/gx_state.h"

#define VRAMCNT_A REG8(0x04000240)
#define VRAMCNT_B REG8(0x04000241)
#define VRAMCNT_C REG8(0x04000242)
#define VRAMCNT_D REG8(0x04000243)
#define VRAMCNT_E REG8(0x04000244)
#define VRAMCNT_F REG8(0x04000245)
#define VRAMCNT_G REG8(0x04000246)
#define VRAMCNT_H REG8(0x04000248)
#define VRAMCNT_I REG8(0x04000249)

extern "C" void GX_VRAMCNT_SetLCDC_(int banks);

extern "C" void GX_SetBankForSubBG(int subBg)
{
    G_023c1914.lcdc = (u16)(~subBg & (G_023c1914.lcdc | G_023c1914.subBg));
    G_023c1914.subBg = (u16)subBg;

    switch (subBg) {
    case 0x4:
        VRAMCNT_C = 0x84;
        break;
    case 0x180:
        VRAMCNT_I = 0x81;
    case 0x80:
        VRAMCNT_H = 0x81;
        break;
    case 0:
    default:
        break;
    }
    GX_VRAMCNT_SetLCDC_(G_023c1914.lcdc);
}
