// flags: -O4,p
#include "include/gx_state.h"
#include "include/nitro/gx/gx_vramcnt.h"
#include "include/nitro/os/system.h"

#pragma push
#pragma thumb on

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
#pragma pop

#pragma push
#pragma thumb on

#define VRAMCNT_A REG8(0x04000240)
#define VRAMCNT_B REG8(0x04000241)
#define VRAMCNT_C REG8(0x04000242)
#define VRAMCNT_D REG8(0x04000243)
#define VRAMCNT_E REG8(0x04000244)
#define VRAMCNT_F REG8(0x04000245)
#define VRAMCNT_G REG8(0x04000246)

void GX_SetBankForBG(int bg)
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
#pragma pop

#pragma push
#pragma thumb on

void GX_SetBankForOBJ(int obj)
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
#pragma pop

#pragma push
// Adds the given VRAM banks to the LCDC mapping.

#pragma thumb on

void GX_SetBankForLCDC(int lcdc)
{
    G_023c1914.lcdc |= lcdc;
    GX_VRAMCNT_SetLCDC_(lcdc);
}
#pragma pop

#pragma push
#pragma thumb on

#define VRAMCNT_H REG8(0x04000248)
#define VRAMCNT_I REG8(0x04000249)

void GX_SetBankForSubBG(int subBg)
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
#pragma pop

#pragma push
#pragma thumb on

void GX_SetBankForSubOBJ(int subObj)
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
#pragma pop

#pragma push
#pragma thumb on

u32 GX_DisableBankForX_(u16 *banks)
{
    u32 vram = *banks;

    *banks = 0;
    if (vram & 0x001) REG8(0x04000240) = 0;
    if (vram & 0x002) REG8(0x04000241) = 0;
    if (vram & 0x004) REG8(0x04000242) = 0;
    if (vram & 0x008) REG8(0x04000243) = 0;
    if (vram & 0x010) REG8(0x04000244) = 0;
    if (vram & 0x020) REG8(0x04000245) = 0;
    if (vram & 0x040) REG8(0x04000246) = 0;
    if (vram & 0x080) REG8(0x04000248) = 0;
    if (vram & 0x100) REG8(0x04000249) = 0;
    OSi_ReleaseResourcesOwnedBy((u16)vram, G_023c1912);
    return vram;
}
#pragma pop

#pragma push
// Turns off every VRAM bank currently mapped to LCDC and returns them.

#pragma thumb on

u32 GX_DisableBankForLCDC(void)
{
    return GX_DisableBankForX_(&G_023c1914.lcdc);
}
#pragma pop
