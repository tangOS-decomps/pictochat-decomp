// flags: -O4,p
#include "include/font.h"

#pragma push
#pragma thumb on

// Points font at its glyph block and character map.
void Font_Init(Font *font, const FontGlyphHeader *glyphs, const FontMapHeader *map)
{
    font->numGlyphs = glyphs->numGlyphs;
    font->size = glyphs->size;
    font->widths = glyphs->widths;
    font->bitmaps = font->widths + font->numGlyphs;
    font->glyphWords = (font->size.width * font->size.height + 15) >> 4;
    font->defaultGlyph = 0;
    font->flags.loaded = 1;
    font->flags.unk_1 = 1;

    // Section offsets count from the offset table at map + 8.
    const u32 *offsets = &map->rangeOffset;
    font->numCodes = *(const u16 *)((const u8 *)map + offsets[1] + 8);
    font->codes = (const u16 *)((const u8 *)map + 0xc + offsets[1]);
    font->numRanges = *(const u16 *)((const u8 *)map + map->rangeOffset + 8);
    font->ranges = (const FontCodeRange *)((const u8 *)map + 0xa + map->rangeOffset);
}
#pragma pop

#pragma push
#pragma thumb on

void FontCanvas_Init(FontTarget *target, u16 *pixels, u16 width, u16 height, int locked, const Font *fonts)
{
    target->canvas.pixels = pixels;
    target->canvas.width = width;
    target->canvas.height = height;
    target->canvas.locked = locked;
    target->fonts = fonts;
}
#pragma pop

#pragma push
#pragma thumb on

// Binary search for code in the sorted table[lo..hi]; returns base plus the
// position found, or notFound.
int Font_FindCode(u16 code, int lo, int hi, const u16 *table, u16 base, u16 notFound)
{
    while (lo <= hi) {
        int mid = lo + ((hi - lo) >> 1);
        if (table[mid] > code)
            hi = mid - 1;
        else if (table[mid] < code)
            lo = mid + 1;
        else
            return base + mid;
    }
    return notFound;
}
#pragma pop

void FontCanvas_DrawPixel(FontCanvas *canvas, int x, int y, int color)
{
    if (canvas->locked == 0) {
        FUN_0232dbd0(canvas, x, y, color);
    }
}

#pragma push
#pragma thumb on

void Font_DrawChar(const Font *font, FontCanvas *canvas, int x, int y, u16 code, int color)
{
    u16 glyph = FUN_0232db60(font, code);
    FUN_0232dc8c(font, canvas, x, y, glyph, color);
}
#pragma pop

// How far a line of the given width moves right inside its block.
int Font_GetJustifyOffset(FontAlign align, int width)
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

#pragma push
#pragma thumb on

// Draws a multi-line string. hAlign/vAlign place the whole block around a
// point; hAlign's justify field also lines each row up inside the block.
void Font_DrawString(const Font *font, FontCanvas *canvas, FontAlign hAlign, FontAlign vAlign,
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
#pragma pop

#pragma push
#pragma thumb on

// Each widths entry holds the left bearing in its low byte and the advance in
// its high byte.
u32 Font_GetCharAdvance(const Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    return ((u32)font->widths[glyph] << 16) >> 24;
}
#pragma pop

#pragma push
#pragma thumb on

// Width of the line starting at str (letter spacing between characters, not
// after the last). Returns the start of the next line, or NULL at the end.
const u16 *Font_MeasureLine(const Font *font, const u16 *str, int *outWidth, int spacing)
{
    int width = 0;
    u16 c;
    while ((c = *str) != 0) {
        if (c == '\n') {
            if (outWidth != NULL) {
                if (width > spacing)
                    width -= spacing;
                *outWidth = width;
            }
            return str + 1;
        }
        if (c != '\r')
            width += spacing + Font_GetCharAdvance(font, c);
        str++;
    }
    if (outWidth != NULL) {
        if (width > spacing)
            width -= spacing;
        *outWidth = width;
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma thumb on

// Width of the widest line.
int Font_GetTextWidth(const Font *font, const u16 *str, int spacing)
{
    int maxWidth = 0;
    int width = 0;
    while (str != NULL) {
        str = Font_MeasureLine(font, str, &width, spacing);
        if (maxWidth < width)
            maxWidth = width;
    }
    return maxWidth;
}
#pragma pop

// One line height, plus line height and spacing for every newline.
int Font_GetTextHeight(const Font *font, const u16 *str, int lineSpacing)
{
    int height = font->size.height;
    u16 c = *str;
    if (c != 0) {
        lineSpacing += height;
        do {
            if (c == '\n')
                height += lineSpacing;
            str++;
            c = *str;
        } while (c != 0);
    }
    return height;
}

#pragma push
#pragma thumb on

u32 Font_GetCharLeft(const Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    return ((u32)font->widths[glyph] << 24) >> 24;
}
#pragma pop

#pragma push
#pragma thumb on

// Makes code's glyph the one drawn for codes the font does not have.
int Font_SetDefaultChar(Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    if (glyph != font->defaultGlyph) {
        font->defaultGlyph = glyph;
        return TRUE;
    }
    return FALSE;
}
#pragma pop

// Where the text block starts so that align.pos lands on its anchor point.
int Font_GetStartX(FontAlign align, int width)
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

// Where the text block starts so that align.pos lands on its anchor point.
int Font_GetStartY(FontAlign align, int height)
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
