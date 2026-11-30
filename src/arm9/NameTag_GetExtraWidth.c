// decomp: module=unk_autoload_0 addr=0x023279a4 name=NameTag_GetExtraWidth
#include "include/draw_canvas.h"

// Scales `b` by however far `a` exceeds 0x32, halved; zero at or below 0x32.
//
// The multiply operands are ordered `b * (a - 0x32)`. The other order is the same
// value but drops the register move the ROM has, one instruction short.

#pragma thumb on
int NameTag_GetExtraWidth(int a, int b)
{
    if (a <= 0x32) return 0;
    return (b * (a - 0x32)) / 2;
}
