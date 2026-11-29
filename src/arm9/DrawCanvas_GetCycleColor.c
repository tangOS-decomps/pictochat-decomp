// decomp: module=unk_autoload_0 addr=0x023253ec name=DrawCanvas_GetCycleColor
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

int DrawCanvas_GetCycleColor(DrawCanvas *canvas)
{
    return canvas->rainbowCounter / RAINBOW_FRAMES_PER_COLOR % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
}
