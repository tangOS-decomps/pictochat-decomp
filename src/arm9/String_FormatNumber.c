// decomp: module=unk_autoload_0 addr=0x023227e0 name=String_FormatNumber
#pragma optimize_for_size on
#include "include/game_common.h"

extern const u16 G_0233a01c[10];
extern u16 *String_FormatTwoDigits(u16 *dest, int value);

u16 *String_FormatNumber(u16 *dest, int value)
{
    if (value < 10) {
        dest[0] = G_0233a01c[value];
        dest[1] = 0;
        return &dest[1];
    }
    return String_FormatTwoDigits(dest, value);
}
