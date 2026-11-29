// decomp: module=unk_autoload_0 addr=0x02328da8 name=SubScreen_LoadColorPalette
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

/* Eight sub-screen OBJ palette colours tinted for one favourite colour. */
typedef struct {
    u16 colors[8];
} ColorRamp;

extern ColorRamp G_023488e4;
extern ColorRamp G_023488f4;
extern u16 G_0233a0ec;
extern u16 G_023486ea;

void GXS_LoadOBJPltt(const void *src, u32 offset, u32 size);

void SubScreen_LoadColorPalette(int color)
{
    ColorRamp *ramps = (ColorRamp *)((u8 *)&G_023488e4 + 0x100);

    GXS_LoadOBJPltt(&ramps[color], 0xd0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&G_023488f4, 0xf0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&ramps[color].colors[5], 0xf2, sizeof(u16));
    GXS_LoadOBJPltt(&ramps[color], 0xb0, sizeof(ColorRamp));
    GXS_LoadOBJPltt(&G_0233a0ec, 0xb8, sizeof(u16));
    GXS_LoadOBJPltt(&G_023486ea, 0xb8, sizeof(u16));
}
