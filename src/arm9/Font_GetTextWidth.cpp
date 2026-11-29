//cpp
// decomp: module=unk_autoload_0 addr=0x0232dec8 name=Font_GetTextWidth
#pragma thumb on
#include "include/font.h"


// Width of the widest line.
extern "C" int Font_GetTextWidth(const Font *font, const u16 *str, int spacing)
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
