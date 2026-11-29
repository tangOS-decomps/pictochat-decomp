//cpp
// decomp: module=unk_autoload_0 addr=0x0232dd40 name=Font_DrawString
#pragma thumb on
#include "include/font.h"

// Draws a multi-line string. hAlign/vAlign place the whole block around a
// point; hAlign's justify field also lines each row up inside the block.
extern "C" void Font_DrawString(const Font *font, FontCanvas *canvas, FontAlign hAlign, FontAlign vAlign,
                             int letterSpacing, int lineSpacing, const u16 *str, int color)
{
    int textWidth = Font_GetTextWidth(font, str, letterSpacing);
    int textHeight = Font_GetTextHeight(font, str, lineSpacing);
    int left = Font_GetStartX(hAlign, textWidth);
    int lineEnd;
    int y = Font_GetStartY(vAlign, textHeight);
    int x = left + Font_GetJustifyOffset(hAlign, textWidth);
    int lineWidth;
    u16 c;

    lineEnd = x;
    Font_MeasureLine(font, str, &lineWidth, letterSpacing);
    x -= Font_GetJustifyOffset(hAlign, lineWidth);
    while ((c = *str) != 0) {
        if (c == '\n') {
            Font_MeasureLine(font, str + 1, &lineWidth, letterSpacing);
            x = lineEnd - Font_GetJustifyOffset(hAlign, lineWidth);
            y += font->size.height + lineSpacing;
        } else if (c != '\r') {
            u16 glyph = FUN_0232db60(font, c);
            FUN_0232dc8c(font, canvas, x - (((u32)font->widths[glyph] << 24) >> 24), y, glyph, color);
            x += letterSpacing + (((u32)font->widths[glyph] << 16) >> 24);
        }
        str++;
    }
}
