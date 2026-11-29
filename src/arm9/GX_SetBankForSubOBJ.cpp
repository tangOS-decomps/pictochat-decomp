//cpp
// decomp: module=unk_autoload_0 addr=0x023370a0 name=GX_SetBankForSubOBJ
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

extern "C" void GX_SetBankForSubOBJ(int subObj)
{
    G_023c1914.lcdc = (u16)(~subObj & (G_023c1914.lcdc | G_023c1914.subObj));
    G_023c1914.subObj = (u16)subObj;

    switch (subObj) {
    case 0x8:
        VRAMCNT_D = 0x84;
        break;
    case 0x100:
        VRAMCNT_I = 0x82;
        break;
    case 0:
    default:
        break;
    }
    GX_VRAMCNT_SetLCDC_(G_023c1914.lcdc);
}
