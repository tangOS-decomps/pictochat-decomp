//cpp
// decomp: module=unk_autoload_0 addr=0x02336e04 name=GX_SetBankForBG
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

extern "C" void GX_SetBankForBG(int bg)
{
    G_023c1914.lcdc = (u16)(~bg & (G_023c1914.lcdc | G_023c1914.bg));
    G_023c1914.bg = (u16)bg;

    switch (bg) {
    case 0x8:
        VRAMCNT_D = 0x81;
        break;
    case 0xc:
        VRAMCNT_D = 0x89;
    case 0x4:
        VRAMCNT_C = 0x81;
        break;
    case 0xe:
        VRAMCNT_D = 0x91;
    case 0x6:
        VRAMCNT_C = 0x89;
    case 0x2:
        VRAMCNT_B = 0x81;
        break;
    case 0xf:
        VRAMCNT_D = 0x99;
    case 0x7:
        VRAMCNT_C = 0x91;
    case 0x3:
        VRAMCNT_B = 0x89;
    case 0x1:
        VRAMCNT_A = 0x81;
        break;
    case 0xb:
        VRAMCNT_A = 0x81;
        VRAMCNT_B = 0x89;
        VRAMCNT_D = 0x91;
        break;
    case 0xd:
        VRAMCNT_D = 0x91;
    case 0x5:
        VRAMCNT_A = 0x81;
        VRAMCNT_C = 0x89;
        break;
    case 0x9:
        VRAMCNT_A = 0x81;
        VRAMCNT_D = 0x89;
        break;
    case 0xa:
        VRAMCNT_B = 0x81;
        VRAMCNT_D = 0x89;
        break;
    case 0x70:
        VRAMCNT_G = 0x99;
    case 0x30:
        VRAMCNT_F = 0x91;
    case 0x10:
        VRAMCNT_E = 0x81;
        break;
    case 0x50:
        VRAMCNT_G = 0x91;
        VRAMCNT_E = 0x81;
        break;
    case 0x60:
        VRAMCNT_G = 0x89;
    case 0x20:
        VRAMCNT_F = 0x81;
        break;
    case 0x40:
        VRAMCNT_G = 0x81;
        break;
    case 0:
    default:
        break;
    }
    GX_VRAMCNT_SetLCDC_(G_023c1914.lcdc);
}
