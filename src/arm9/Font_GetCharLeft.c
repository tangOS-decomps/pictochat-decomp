#pragma thumb on
#include "include/font.h"

u32 Font_GetCharLeft(const Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    return ((u32)font->widths[glyph] << 24) >> 24;
}
