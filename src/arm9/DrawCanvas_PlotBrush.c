// decomp: module=unk_autoload_0 addr=0x02325308 name=DrawCanvas_PlotBrush
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

void ColorCycle_EmptyHook(void);

void DrawCanvas_PlotBrush(DrawCanvas *canvas, int x, int y)
{
    int color;
    int size;
    int half;
    int col;
    int row;

    color = 0;
    size = 1;
    switch (canvas->pen.tool) {
    case PEN_TOOL_ERASER:
        size = 4;
        break;
    case PEN_TOOL_PEN:
        color = size;
        size = 2;
        switch (canvas->rainbowMode) {
        case RAINBOW_OFF:
        case RAINBOW_MODE_2:
            break;
        case RAINBOW_BY_X:
            color = x % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            break;
        case RAINBOW_BY_Y:
            color = y % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            break;
        case RAINBOW_CYCLE:
            color = canvas->rainbowCounter / RAINBOW_FRAMES_PER_COLOR % RAINBOW_COLOR_COUNT + RAINBOW_FIRST_COLOR;
            ColorCycle_EmptyHook();
            break;
        }
        canvas->rainbowCounter++;
        break;
    }

    switch (canvas->pen.shape) {
    case PEN_SHAPE_DOT:
        FUN_0232529c(canvas->layers[0].pixels, x, y, color);
        break;
    case PEN_SHAPE_SQUARE:
        half = size / 2;
        for (row = 0; row < size; row++) {
            for (col = 0; col < size; col++) {
                FUN_0232529c(canvas->layers[0].pixels, x - half + col, y - half + row, color);
            }
        }
        break;
    }
}
