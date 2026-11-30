// flags: -O4,p
#include "include/game_common.h"

#pragma push
#pragma optimize_for_size on

extern const u16 G_0233a01c[10];    /* the digit characters '0'..'9' */

u16 *String_FormatTwoDigits(u16 *dest, int value)
{
    dest[0] = G_0233a01c[value / 10 % 10];
    dest[1] = G_0233a01c[value % 10];
    dest[2] = 0;
    return &dest[2];
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 *String_FormatNumber(u16 *dest, int value)
{
    if (value < 10) {
        dest[0] = G_0233a01c[value];
        dest[1] = 0;
        return &dest[1];
    }
    return String_FormatTwoDigits(dest, value);
}
#pragma pop
