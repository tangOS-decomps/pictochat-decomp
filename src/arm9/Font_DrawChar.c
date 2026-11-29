// decomp: module=unk_autoload_0 addr=0x0232dc5c name=Font_DrawChar
#pragma thumb on
#include "include/font.h"

void Font_DrawChar(const Font *font, FontCanvas *canvas, int x, int y, u16 code, int color)
{
    u16 glyph = FUN_0232db60(font, code);
    FUN_0232dc8c(font, canvas, x, y, glyph, color);
}
