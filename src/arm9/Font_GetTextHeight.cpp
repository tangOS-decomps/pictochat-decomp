//cpp
// decomp: module=unk_autoload_0 addr=0x0232def4 name=Font_GetTextHeight
#include "include/font.h"

// One line height, plus line height and spacing for every newline.
extern "C" int Font_GetTextHeight(const Font *font, const u16 *str, int lineSpacing)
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
