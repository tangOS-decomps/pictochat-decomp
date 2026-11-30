#include "include/font.h"

void FontCanvas_DrawPixel(FontCanvas *canvas, int x, int y, int color)
{
    if (canvas->locked == 0) {
        FUN_0232dbd0(canvas, x, y, color);
    }
}
