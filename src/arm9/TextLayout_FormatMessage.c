// decomp: module=unk_autoload_0 addr=0x02329668 name=TextLayout_FormatMessage
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

#define TEXT_NAME_MARK      0x2229  /* replaced by the name argument */
#define TEXT_DIGIT_MARK     0x22bf  /* replaced by the digit argument */
#define TEXT_DIGIT_GLYPH_0  0xe029

extern const u16 *StringTable_GetString(int id);
extern u16 *FUN_023346a8(const u16 *string, u16 ch);
extern void FUN_02334610(u16 *dest, const u16 *src);
extern void FUN_0233465c(u16 *dest, const u16 *src);

void TextLayout_FormatMessage(u16 *out, int digit, const u16 *name, int id)
{
    const u16 *format = StringTable_GetString(id);
    const u16 *rest = FUN_023346a8(format, TEXT_NAME_MARK);
    u16 *mark;
    u16 glyph;

    FUN_02334610(out, format);
    if (name != NULL) {
        mark = FUN_023346a8(out, TEXT_NAME_MARK);
        if (mark != NULL) {
            FUN_02334610(mark, name);
        }
        FUN_0233465c(out, rest + 1);
    }
    mark = FUN_023346a8(out, TEXT_DIGIT_MARK);
    glyph = (u16)(digit + TEXT_DIGIT_GLYPH_0);
    while (mark != NULL) {
        *mark = glyph;
        mark = FUN_023346a8(mark + 1, TEXT_DIGIT_MARK);
    }
}
