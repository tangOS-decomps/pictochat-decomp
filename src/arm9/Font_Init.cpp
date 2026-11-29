//cpp
// decomp: module=unk_autoload_0 addr=0x0232daa8 name=Font_Init
#pragma thumb on
#include "include/font.h"

// Points font at its glyph block and character map.
extern "C" void Font_Init(Font *font, const FontGlyphHeader *glyphs, const FontMapHeader *map)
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
