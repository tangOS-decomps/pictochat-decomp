// decomp: module=unk_autoload_0 addr=0x02322d70 name=ColorCycle_Init
#include "include/screen_fade.h"

#pragma optimize_for_size on

void ColorCycle_Init(int color)
{
    ColorCycleState *state = &G_0238ede0;

    state->skipPaletteNumber = 0;
    state->paletteNumber = (color + 8) & 15;
    state->frameCounter = 0;
}
