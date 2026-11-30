// decomp: module=unk_autoload_0 addr=0x02322cd8 name=ColorCycle_Step
#include "include/screen_fade.h"
#include "include/msl_printf.h"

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
