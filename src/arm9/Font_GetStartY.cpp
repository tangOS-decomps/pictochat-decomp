//cpp
// decomp: module=unk_autoload_0 addr=0x0232df74 name=Font_GetStartY
#include "include/font.h"

// Where the text block starts so that align.pos lands on its anchor point.
extern "C" int Font_GetStartY(FontAlign align, int height)
{
    FontAlign *a = &align;
    int pos = a->pos;
    int anchor = a->anchor;
    switch (anchor) {
    case FONT_ALIGN_CENTER:
        return pos - (height + 1) / 2;
    case FONT_ALIGN_END:
        return pos - height;
    default:
        return pos;
    }
}
