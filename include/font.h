#ifndef FONT_H
#define FONT_H

// Bitmap font: a glyph block (widths then 1bpp bitmaps) and a character map
// (ranges of consecutive codes, then a sorted list of single codes).

#include "include/nds/types.h"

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

#ifdef __cplusplus
}
#endif

#endif // FONT_H
