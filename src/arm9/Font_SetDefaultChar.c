#pragma thumb on
#include "include/font.h"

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
