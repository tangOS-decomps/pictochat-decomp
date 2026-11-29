//cpp
// decomp: module=unk_autoload_0 addr=0x0232df40 name=Font_GetStartX
#include "include/font.h"

// Where the text block starts so that align.pos lands on its anchor point.
extern "C" int Font_GetStartX(FontAlign align, int width)
{
    FontAlign *a = &align;
    int pos = a->pos;
    int anchor = a->anchor;
    switch (anchor) {
    case FONT_ALIGN_CENTER:
        return pos - (width + 1) / 2;
    case FONT_ALIGN_END:
        return pos - width;
    default:
        return pos;
    }
}
