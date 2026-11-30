// The five fixed-message formatters. Each one copies its string-table message into
// out through TextLayout_FormatMessage, filling in the name and digit marks.
#include "include/TextLayoutEngine.h"

void TextLayout_DrawText(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 5);
}

void TextLayout_DrawGlyph(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 6);
}

void TextLayout_SetFont(u16 *out, const u16 *name)
{
    TextLayout_FormatMessage(out, 0, name, 4);
}

void TextLayout_SetSpacing(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x34);
}

void TextLayout_SetLineHeight(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x39);
}
