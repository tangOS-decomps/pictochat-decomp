#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

int DrawCanvas_GetCycleColor(DrawCanvas *canvas)
{
    return canvas->rainbowCounter / RAINBOW_FRAMES_PER_COLOR % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
}
