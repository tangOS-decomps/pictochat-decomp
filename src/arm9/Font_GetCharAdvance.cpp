//cpp
// decomp: module=unk_autoload_0 addr=0x0232de60 name=Font_GetCharAdvance
#pragma thumb on
#include "include/font.h"

// Each widths entry holds the left bearing in its low byte and the advance in
// its high byte.
extern "C" u32 Font_GetCharAdvance(const Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    return ((u32)font->widths[glyph] << 16) >> 24;
}
