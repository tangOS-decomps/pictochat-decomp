// decomp: module=unk_autoload_0 addr=0x02322d30 name=ColorCycle_Apply
#include "include/screen_fade.h"
#include "include/msl_printf.h"

#pragma optimize_for_size on

void ColorCycle_Apply(void)
{
    char text[32];

    FUN_02334564(text, "plt_number %d \n", G_0238ede0.paletteNumber);
    FUN_02334564(text, "init plt_number %d \n", G_0238ede0.skipPaletteNumber);
    ColorCycle_LoadColor(G_0238ede0.paletteNumber);
}
