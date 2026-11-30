// flags: -O4,p
#include "include/nitro/gx/g2.h"
#include "include/nds/types.h"

#pragma push
// NitroSDK BG screen-base getter: the screen base is split
// across two hardware registers, a per-background field in BG0CNT (0x04000008)
// and a screen-wide field in DISPCNT (0x04000000), and the two are scaled and
// added onto the BG VRAM base 0x06000000.
//
// The association of the three terms is load-bearing, not cosmetic. The ROM
// computes bg + (disp + base); writing it left-to-right as (base + disp) + bg
// reorders the adds and stops matching, so the parentheses below must stay.

#pragma thumb on
void *G2_GetBG0ScrPtr(void)
{
    return (void *)(((((*(volatile unsigned short *)0x04000008) & 0x1f00) >> 8) * 0x800)
        + (((((*(volatile unsigned int *)0x04000000) & 0x38000000) >> 27) * 0x10000) + 0x06000000));
}
#pragma pop

#pragma push
// Sub-engine BG0 screen base: the screen-base field
// of DB_BG0CNT scaled onto the sub BG VRAM base 0x06200000.

#pragma thumb on
void *G2S_GetBG0ScrPtr(void)
{
    return (void *)(((*(volatile unsigned short *)0x04001008 & 0x1f00) >> 8) * 0x800 + 0x06200000);
}
#pragma pop

#pragma push
// NitroSDK BG screen-base getter: the screen base is split
// across two hardware registers, a per-background field in BG1CNT (0x0400000a)
// and a screen-wide field in DISPCNT (0x04000000), and the two are scaled and
// added onto the BG VRAM base 0x06000000.
//
// The association of the three terms is load-bearing, not cosmetic. The ROM
// computes bg + (disp + base); writing it left-to-right as (base + disp) + bg
// reorders the adds and stops matching, so the parentheses below must stay.

#pragma thumb on
void *G2_GetBG1ScrPtr(void)
{
    return (void *)(((((*(volatile unsigned short *)0x0400000a) & 0x1f00) >> 8) * 0x800)
        + (((((*(volatile unsigned int *)0x04000000) & 0x38000000) >> 27) * 0x10000) + 0x06000000));
}
#pragma pop

#pragma push
// Sub-engine BG1 screen base: G2S_GetBG0ScrPtr against DB_BG1CNT.

#pragma thumb on
void *G2S_GetBG1ScrPtr(void)
{
    return (void *)(((*(volatile unsigned short *)0x0400100a & 0x1f00) >> 8) * 0x800 + 0x06200000);
}
#pragma pop

#pragma push
#pragma thumb off
void *G2_GetBG2ScrPtr(void)
{
    u32 bgMode = REG32(0x04000000) & 7;
    u32 cnt = REG16(0x0400000C);
    u32 offset = ((REG32(0x04000000) & 0x38000000) >> 27) * 0x10000;
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06000000 + offset + base * 0x800);
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + base * 0x4000);
        } else {
            return (void *)(0x06000000 + offset + base * 0x800);
        }
    case 6:
        return (void *)0x06000000;
    default:
        return 0;
    }
}
#pragma pop

#pragma push
#pragma thumb on

void *G2S_GetBG2ScrPtr(void)
{
    u32 bgMode = REG32(0x04001000) & 7;
    u32 cnt = REG16(0x0400100C);
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06200000 + base * 0x800);
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06200000 + base * 0x4000);
        } else {
            return (void *)(0x06200000 + base * 0x800);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
#pragma pop

#pragma push
#pragma thumb off
void *G2_GetBG3ScrPtr(void)
{
    u32 bgMode = REG32(0x04000000) & 7;
    u32 cnt = REG16(0x0400000E);
    u32 offset = ((REG32(0x04000000) & 0x38000000) >> 27) * 0x10000;
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x06000000 + offset + base * 0x800);
    case 3:
    case 4:
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + base * 0x4000);
        } else {
            return (void *)(0x06000000 + offset + base * 0x800);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
#pragma pop

#pragma push
#pragma thumb on

void *G2S_GetBG3ScrPtr(void)
{
    u32 bgMode = REG32(0x04001000) & 7;
    u32 cnt = REG16(0x0400100E);
    u32 base = (cnt & 0x1f00) >> 8;

    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (void *)(0x06200000 + base * 0x800);
    case 3:
    case 4:
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06200000 + base * 0x4000);
        } else {
            return (void *)(0x06200000 + base * 0x800);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
#pragma pop

#pragma push
// NitroSDK BG character-base getter, the shape of G2_GetBG0CharPtr: the character base is split
// across two hardware registers, a per-background field in BG0CNT (0x04000008)
// and a screen-wide field in DISPCNT (0x04000000), and the two are scaled and
// added onto the BG VRAM base 0x06000000.
//
// The association of the three terms is load-bearing, not cosmetic. The ROM
// computes bg + (disp + base); writing it left-to-right as (base + disp) + bg
// reorders the adds and stops matching, so the parentheses below must stay.

#pragma thumb on
void *G2_GetBG0CharPtr(void)
{
    return (void *)(((((*(volatile unsigned short *)0x04000008) & 0x3c) >> 2) * 0x4000)
        + (((((*(volatile unsigned int *)0x04000000) & 0x7000000) >> 24) * 0x10000) + 0x06000000));
}
#pragma pop

#pragma push
// NitroSDK BG character-base getter, the shape of G2_GetBG1CharPtr: the character base is split
// across two hardware registers, a per-background field in BG1CNT (0x0400000a)
// and a screen-wide field in DISPCNT (0x04000000), and the two are scaled and
// added onto the BG VRAM base 0x06000000.
//
// The association of the three terms is load-bearing, not cosmetic. The ROM
// computes bg + (disp + base); writing it left-to-right as (base + disp) + bg
// reorders the adds and stops matching, so the parentheses below must stay.

#pragma thumb on
void *G2_GetBG1CharPtr(void)
{
    return (void *)(((((*(volatile unsigned short *)0x0400000a) & 0x3c) >> 2) * 0x4000)
        + (((((*(volatile unsigned int *)0x04000000) & 0x7000000) >> 24) * 0x10000) + 0x06000000));
}
#pragma pop

void *G2S_GetBG1CharPtr(void) {
    unsigned short val = *(unsigned short *)0x0400100a;
    int field = (val & 0x3c) >> 2;
    return (void *)((field << 14) + 0x06200000);
}

#pragma push
#pragma thumb on
void *G2_GetBG2CharPtr(void)
{
    volatile int *disp = (volatile int *)0x04000000;
    volatile unsigned short *dispstat = (volatile unsigned short *)0x0400000c;

    int mode = *disp & 7;
    unsigned int stat = *dispstat;

    if (mode < 5 || (stat & 0x80) == 0) {
        return (void *)((((*(volatile unsigned int *)disp & 0x07000000) >> 24) << 16) +
                        0x06000000 + (((stat & 0x3c) >> 2) << 14));
    }
    return 0;
}
#pragma pop

#pragma push
// Sub-engine BG character base getter. Reads the display mode from the low 3
// bits of sub DISPCNT (0x04001000) and the BG0 control word from sub BG0CNT
// (0x0400100c); in modes 5 and up with the BG0CNT bit-7 flag set the background
// is not a character background at all and there is no pointer to return.
//
// Three details are load-bearing:
//   * the mode is read through `int`, giving the signed `blt` the ROM uses;
//     an unsigned read gives `bcc`.
//   * the control word is held in `unsigned int`, giving the logical `lsrs`;
//     `unsigned short` promotes to int and yields an arithmetic `asrs`.
//   * the pointer return is the if-body and `return 0` is the fallthrough. The
//     natural spelling (`if (bad) return 0;` first) inlines the zero path
//     instead of placing it after the body, and stops matching.

#pragma thumb on
void *G2S_GetBG2CharPtr(void)
{
    int mode = *(volatile int *)0x04001000 & 7;
    unsigned int cnt = *(volatile unsigned short *)0x0400100c;
    if (mode < 5 || (cnt & 0x80) == 0)
        return (void *)(((cnt & 0x3c) >> 2) * 0x4000 + 0x06200000);
    return 0;
}
#pragma pop

#pragma push
// Sub-engine BG1 character base getter - the G2S_GetBG2CharPtr shape with a two-sided
// mode range: the pointer is valid below mode 3, or below mode 6 when the BG1CNT
// bit-7 flag is clear.

#pragma thumb on
void *G2S_GetBG3CharPtr(void)
{
    int mode = *(volatile int *)0x04001000 & 7;
    unsigned int cnt = *(volatile unsigned short *)0x0400100e;
    if (mode < 3 || (mode < 6 && (cnt & 0x80) == 0))
        return (void *)(((cnt & 0x3c) >> 2) * 0x4000 + 0x06200000);
    return 0;
}
#pragma pop
