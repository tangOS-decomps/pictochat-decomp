// flags: -O4,p
#include "include/screen_fade.h"
#include "include/msl_printf.h"

#pragma push
#pragma optimize_for_size on

void ColorCycle_Step(void)
{
    char text[32];
    ColorCycleState *state = &G_0238ede0;

    if (++state->frameCounter > 10) {
        s32 next;

        state->frameCounter = 0;
        next = ++state->paletteNumber;
        if (next == state->skipPaletteNumber)
            state->paletteNumber = next + 1;
        if (G_0238ede0.paletteNumber > 15)
            G_0238ede0.paletteNumber = 3;
    }
    FUN_02334564(text, "plt_number %d \n", G_0238ede0.paletteNumber);
    FUN_02334564(text, "init plt_number %d \n", G_0238ede0.skipPaletteNumber);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ColorCycle_Apply(void)
{
    char text[32];

    FUN_02334564(text, "plt_number %d \n", G_0238ede0.paletteNumber);
    FUN_02334564(text, "init plt_number %d \n", G_0238ede0.skipPaletteNumber);
    ColorCycle_LoadColor(G_0238ede0.paletteNumber);
}
#pragma pop

void ColorCycle_EmptyHook(void)
{
}

void ColorCycle_ShowColor(int paletteNumber)
{
    ColorCycle_LoadColor(paletteNumber);
}

#pragma push
#pragma optimize_for_size on

void ColorCycle_Init(int color)
{
    ColorCycleState *state = &G_0238ede0;

    state->skipPaletteNumber = 0;
    state->paletteNumber = (color + 8) & 15;
    state->frameCounter = 0;
}
#pragma pop
