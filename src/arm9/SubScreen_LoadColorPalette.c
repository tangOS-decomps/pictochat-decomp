// decomp: module=unk_autoload_0 addr=0x02328da8 name=SubScreen_LoadColorPalette
#include "include/game_common.h"
#include "include/nitro/gx/gx_load.h"
#include "include/chat_scene.h"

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
