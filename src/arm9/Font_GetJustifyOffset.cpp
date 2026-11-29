//cpp
// decomp: module=unk_autoload_0 addr=0x0232dd18 name=Font_GetJustifyOffset
#include "include/font.h"

// How far a line of the given width moves right inside its block.
extern "C" int Font_GetJustifyOffset(FontAlign align, int width)
{
    FontAlign *a = &align;
    int justify = a->justify;
    if (justify == FONT_ALIGN_CENTER) {
        return (width + 1) / 2;
    }
    if (justify == FONT_ALIGN_END) {
        return width;
    }
    return 0;
}
