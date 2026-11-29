//cpp
// decomp: module=unk_autoload_0 addr=0x02336f68 name=GX_SetBankForOBJ
#pragma thumb on
#include "include/gx_state.h"

#define VRAMCNT_A REG8(0x04000240)
#define VRAMCNT_B REG8(0x04000241)
#define VRAMCNT_C REG8(0x04000242)
#define VRAMCNT_D REG8(0x04000243)
#define VRAMCNT_E REG8(0x04000244)
#define VRAMCNT_F REG8(0x04000245)
#define VRAMCNT_G REG8(0x04000246)

extern "C" void GX_VRAMCNT_SetLCDC_(int banks);

extern "C" void GX_SetBankForOBJ(int obj)
{
    G_023c1914.lcdc = (u16)(~obj & (G_023c1914.lcdc | G_023c1914.obj));
    G_023c1914.obj = (u16)obj;

    switch (obj) {
    case 0x3:
        VRAMCNT_B = 0x8a;
    case 0x1:
        VRAMCNT_A = 0x82;
        break;
    case 0x2:
        VRAMCNT_B = 0x82;
        break;
    case 0x70:
        VRAMCNT_G = 0x9a;
    case 0x30:
        VRAMCNT_F = 0x92;
    case 0x10:
        VRAMCNT_E = 0x82;
        break;
    case 0x50:
        VRAMCNT_G = 0x92;
        VRAMCNT_E = 0x82;
        break;
    case 0x60:
        VRAMCNT_G = 0x8a;
    case 0x20:
        VRAMCNT_F = 0x82;
        break;
    case 0x40:
        VRAMCNT_G = 0x82;
        break;
    case 0:
    default:
        break;
    }
    GX_VRAMCNT_SetLCDC_(G_023c1914.lcdc);
}
