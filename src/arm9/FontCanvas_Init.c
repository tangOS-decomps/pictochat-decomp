// decomp: module=unk_autoload_0 addr=0x0232db10 name=FontCanvas_Init
#pragma thumb on
#include "include/font.h"

void FontCanvas_Init(FontTarget *target, u16 *pixels, u16 width, u16 height, int locked, const Font *fonts)
{
    target->canvas.pixels = pixels;
    target->canvas.width = width;
    target->canvas.height = height;
    target->canvas.locked = locked;
    target->fonts = fonts;
}
