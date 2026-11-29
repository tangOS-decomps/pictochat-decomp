//cpp
// decomp: module=unk_autoload_0 addr=0x0232de74 name=Font_MeasureLine
#pragma thumb on
#include "include/font.h"

// Width of the line starting at str (letter spacing between characters, not
// after the last). Returns the start of the next line, or NULL at the end.
extern "C" const u16 *Font_MeasureLine(const Font *font, const u16 *str, int *outWidth, int spacing)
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
