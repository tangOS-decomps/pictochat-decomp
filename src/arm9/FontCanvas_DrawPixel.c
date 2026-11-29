// decomp: module=unk_autoload_0 addr=0x0232dc4c name=FontCanvas_DrawPixel
#include "include/font.h"

void FontCanvas_DrawPixel(FontCanvas *canvas, int x, int y, int color)
{
    if (canvas->locked == 0) {
        FUN_0232dbd0(canvas, x, y, color);
    }
}
