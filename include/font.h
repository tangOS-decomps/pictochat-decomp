#ifndef FONT_H
#define FONT_H

// Bitmap font: a glyph block (widths then 1bpp bitmaps) and a character map
// (ranges of consecutive codes, then a sorted list of single codes).

#include "include/nds/types.h"

#ifndef NULL
#define NULL 0
#endif
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct FontGlyphSize {
    u16 width : 5;
    u16 height : 5;
    u16 unk_10 : 6;
} FontGlyphSize;

typedef struct FontGlyphHeader {
    u8 unk_00[6];
    u16 numGlyphs;          // 0x06
    FontGlyphSize size;     // 0x08
    u16 widths[1];          // 0x0a: numGlyphs entries, then the bitmaps
} FontGlyphHeader;

typedef struct FontCodeRange {
    u16 first;
    u16 last;
} FontCodeRange;

typedef struct FontMapHeader {
    u8 unk_00[8];
    u32 rangeOffset;        // 0x08: from 0x08 to {u16 count; FontCodeRange ranges[]}
    u32 codeOffset;         // 0x0c: from 0x08 to {u16 count; u16 pad; u16 codes[]}
} FontMapHeader;

typedef struct FontFlags {
    u32 loaded : 1;
    u32 unk_1 : 1;
    u32 unk_2 : 30;
} FontFlags;

// One font descriptor in the font table G_0238db74 (0x20 bytes).
typedef struct Font {
    const u16 *bitmaps;         // 0x00
    const u16 *codes;           // 0x04: sorted single codes
    const FontCodeRange *ranges;    // 0x08
    const u16 *widths;          // 0x0c
    u16 numGlyphs;              // 0x10
    u16 defaultGlyph;           // 0x12
    u16 glyphWords;             // 0x14: bitmap size in halfwords
    FontGlyphSize size;         // 0x16
    u16 numCodes;               // 0x18
    u16 numRanges;              // 0x1a
    FontFlags flags;            // 0x1c
} Font;

// 4bpp tiled bitmap the glyphs are drawn into (8x8 tiles, 32 bytes each).
typedef struct FontCanvas {
    u16 *pixels;                // 0x00
    u16 width;                  // 0x04
    u16 height;                 // 0x06
    u16 locked;                 // 0x08: nonzero blocks drawing
} FontCanvas;

// A canvas together with the font table drawn into it (set up by FontCanvas_Init).
typedef struct FontTarget {
    FontCanvas canvas;          // 0x00
    const Font *fonts;          // 0x0c
} FontTarget;

// Text placement word, passed by value: a signed position, where that point
// sits on the text block (anchor), and how each line sits inside the block
// (justify). Both 2-bit fields use 0 = start, 1 = centre, 2 = end.
typedef struct FontAlign {
    s16 pos : 12;
    u16 anchor : 2;
    u16 justify : 2;
} FontAlign;

enum {
    FONT_ALIGN_START = 0,
    FONT_ALIGN_CENTER = 1,
    FONT_ALIGN_END = 2
};

int Font_FindCode(u16 code, int lo, int hi, const u16 *table, u16 base, u16 notFound);
int FUN_0232db60(const Font *font, u16 code);   // code to glyph index (not matched yet)
void FUN_0232dbd0(FontCanvas *canvas, int x, int y, int color);    // raw pixel write
void FUN_0232dc8c(const Font *font, FontCanvas *canvas, int x, int y, u16 glyph, int color);
void FontCanvas_DrawPixel(FontCanvas *canvas, int x, int y, int color);
void Font_DrawChar(const Font *font, FontCanvas *canvas, int x, int y, u16 code, int color);
int Font_GetJustifyOffset(FontAlign align, int width);
u32 Font_GetCharAdvance(const Font *font, u16 code);
u32 Font_GetCharLeft(const Font *font, u16 code);
int Font_GetTextHeight(const Font *font, const u16 *str, int lineSpacing);
const u16 *Font_MeasureLine(const Font *font, const u16 *str, int *outWidth, int spacing);
int Font_GetTextWidth(const Font *font, const u16 *str, int spacing);
int Font_SetDefaultChar(Font *font, u16 code);
int Font_GetStartX(FontAlign align, int width);
int Font_GetStartY(FontAlign align, int height);
void Font_Init(Font *font, const FontGlyphHeader *glyphs, const FontMapHeader *map);
void FontCanvas_Init(FontTarget *target, u16 *pixels, u16 width, u16 height, int locked, const Font *fonts);
void Font_DrawString(const Font *font, FontCanvas *canvas, FontAlign hAlign, FontAlign vAlign,
                     int letterSpacing, int lineSpacing, const u16 *str, int color);

#ifdef __cplusplus
}
#endif

#endif // FONT_H
