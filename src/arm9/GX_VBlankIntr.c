#include "include/nitro/gx/gx.h"

#pragma thumb on
s32 GX_VBlankIntr(BOOL enable)
{
    volatile unsigned short *reg = (volatile unsigned short *)0x04000004;
    s32 old = *reg & 8;
    if (enable != 0) {
        *reg = *reg | 8;
    } else {
        *reg = *reg & ~8;
    }
    return old;
}
