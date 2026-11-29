// decomp: module=unk_autoload_0 addr=0x023227a8 name=String_FormatTwoDigits
#pragma optimize_for_size on
#include "include/game_common.h"

extern const u16 G_0233a01c[10];    /* the digit characters '0'..'9' */

u16 *String_FormatTwoDigits(u16 *dest, int value)
{
    dest[0] = G_0233a01c[value / 10 % 10];
    dest[1] = G_0233a01c[value % 10];
    dest[2] = 0;
    return &dest[2];
}
