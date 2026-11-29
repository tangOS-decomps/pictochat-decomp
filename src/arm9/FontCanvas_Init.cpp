//cpp
// decomp: module=unk_autoload_0 addr=0x0232db10 name=FontCanvas_Init
#pragma thumb on
#include "include/font.h"

// A canvas together with the font table drawn into it.
typedef struct FontTarget {
    FontCanvas canvas;      // 0x00
    const Font *fonts;      // 0x0c
} FontTarget;

extern "C" void FontCanvas_Init(FontTarget *target, u16 *pixels, int width, int height, int locked, const Font *fonts)
{
    target->canvas.pixels = pixels;
    target->canvas.width = width;
    target->canvas.height = height;
    target->canvas.locked = locked;
    target->fonts = fonts;
}
