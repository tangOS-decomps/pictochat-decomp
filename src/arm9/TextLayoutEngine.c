// The five fixed-message formatters. Each one copies its string-table message into
// out through TextLayout_FormatMessage, filling in the name and digit marks.
#include "include/TextLayoutEngine.h"

// decomp: module=unk_autoload_0 addr=0x02329628 name=TextLayout_DrawText
void TextLayout_DrawText(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 5);
}

// decomp: module=unk_autoload_0 addr=0x02329634 name=TextLayout_DrawGlyph
void TextLayout_DrawGlyph(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 6);
}

// decomp: module=unk_autoload_0 addr=0x02329640 name=TextLayout_SetFont
void TextLayout_SetFont(u16 *out, const u16 *name)
{
    TextLayout_FormatMessage(out, 0, name, 4);
}

// decomp: module=unk_autoload_0 addr=0x02329650 name=TextLayout_SetSpacing
void TextLayout_SetSpacing(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x34);
}

// decomp: module=unk_autoload_0 addr=0x0232965c name=TextLayout_SetLineHeight
void TextLayout_SetLineHeight(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x39);
}
