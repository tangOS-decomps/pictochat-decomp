// flags: -O4,p
#include "include/game_common.h"
#include "include/kana.h"
#include "include/msl_string.h"
#include "include/string_table.h"
// The five fixed-message formatters. Each one copies its string-table message into
// out through TextLayout_FormatMessage, filling in the name and digit marks.
#include "include/TextLayoutEngine.h"

void TextLayout_DrawText(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 5);
}

void TextLayout_DrawGlyph(u16 *out, int digit, const u16 *name)
{
    TextLayout_FormatMessage(out, digit, name, 6);
}

void TextLayout_SetFont(u16 *out, const u16 *name)
{
    TextLayout_FormatMessage(out, 0, name, 4);
}

void TextLayout_SetSpacing(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x34);
}

void TextLayout_SetLineHeight(u16 *out, int digit)
{
    TextLayout_FormatMessage(out, digit, NULL, 0x39);
}

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define TEXT_NAME_MARK      0x2229  /* replaced by the name argument */
#define TEXT_DIGIT_MARK     0x22bf  /* replaced by the digit argument */
#define TEXT_DIGIT_GLYPH_0  0xe029

void TextLayout_FormatMessage(u16 *out, int digit, const u16 *name, int id)
{
    const u16 *format = StringTable_GetString(id);
    const u16 *rest = wcschr(format, TEXT_NAME_MARK);
    u16 *mark;
    u16 glyph;

    wcscpy(out, format);
    if (name != NULL) {
        mark = wcschr(out, TEXT_NAME_MARK);
        if (mark != NULL) {
            wcscpy(mark, name);
        }
        wcscat(out, rest + 1);
    }
    mark = wcschr(out, TEXT_DIGIT_MARK);
    glyph = (u16)(digit + TEXT_DIGIT_GLYPH_0);
    while (mark != NULL) {
        *mark = glyph;
        mark = wcschr(mark + 1, TEXT_DIGIT_MARK);
    }
}
#pragma pop
