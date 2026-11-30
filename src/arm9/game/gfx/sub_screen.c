// flags: -O4,p
#include "include/game_common.h"
#include "include/nitro/gx/g2.h"
#include "include/chat_scene.h"
#include "include/screen_transition.h"
#include "include/nitro/gx/gx_load.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define DISPCNT_WINDOW_MASK 0xE000
#define DISPCNT_OBJ_WINDOW 0x8000
#define PLANE_ALL 0x1f
#define BLEND_PLANES_ALL 0x3f
#define DIM_BRIGHTNESS (-7)

/* Darkens the whole sub screen except what the OBJ window covers. */
void SubScreen_SetDimmed(BOOL dim)
{
    if (dim) {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_WINDOW_MASK) | DISPCNT_OBJ_WINDOW;
        G2S_SetWndOutsidePlane(PLANE_ALL, TRUE);
        G2S_SetWndOBJInsidePlane(PLANE_ALL, FALSE);
        G2x_SetBlendBrightness_((u16 *)&reg_G2S_DB_BLDCNT, BLEND_PLANES_ALL, DIM_BRIGHTNESS);
    } else {
        G2S_SetWndOutsidePlane(PLANE_ALL, TRUE);
        G2S_SetWndOBJInsidePlane(PLANE_ALL, TRUE);
        reg_G2S_DB_BLDCNT = 0;
    }
}
#pragma pop

void G2S_SetWndOutsidePlane(int value, BOOL flag) {
    unsigned short *reg = (unsigned short *)0x0400104a;
    unsigned int v = (*reg & ~0x3f) | value;
    if (flag != 0) {
        v |= 0x20;
    }
    *reg = (unsigned short)v;
}

#pragma push
// Writes a 6-bit field into sub BG2CNT (0x0400104a) and optionally sets bit 13.
//
// The ROM never materialises 0x2000: it reuses the pool word holding the register
// address and shifts it right by 13, which happens to produce exactly 0x2000.
// That is the compiler's own constant reuse, so the C just says `| 0x2000`.

#pragma thumb on
void G2S_SetWndOBJInsidePlane(int a, BOOL b)
{
    unsigned short *p = (unsigned short *)0x0400104a;
    int v = (~0x3f00 & *p) | (a << 8);
    if (b != 0) v |= 0x2000;
    *p = (unsigned short)v;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/* Eight sub-screen OBJ palette colours tinted for one favourite colour. */
typedef struct {
    u16 colors[8];
} ColorRamp;

extern ColorRamp G_023488f4;
extern u16 G_0233a0ec;
extern u16 G_023486ea;

void SubScreen_LoadColorPalette(int color)
{
    ColorRamp *ramps = (ColorRamp *)G_023488e4 + 16;  /* the ramps start 0x100 bytes in */

    GXS_LoadOBJPltt(&ramps[color], 0xd0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&G_023488f4, 0xf0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&ramps[color].colors[5], 0xf2, sizeof(u16));
    GXS_LoadOBJPltt(&ramps[color], 0xb0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&G_0233a0ec, 0xb8, sizeof(u16));
    GXS_LoadOBJPltt(&G_023486ea, 0xb8, sizeof(u16));
}
#pragma pop
