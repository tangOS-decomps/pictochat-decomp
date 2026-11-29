//cpp
// decomp: module=unk_autoload_0 addr=0x0232df28 name=Font_SetDefaultChar
#pragma thumb on
#include "include/font.h"

// Makes code's glyph the one drawn for codes the font does not have.
extern "C" int Font_SetDefaultChar(Font *font, u16 code)
{
    int glyph = FUN_0232db60(font, code);
    if (glyph != font->defaultGlyph) {
        font->defaultGlyph = glyph;
        return TRUE;
    }
    return FALSE;
}
