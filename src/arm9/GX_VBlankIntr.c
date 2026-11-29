// decomp: module=unk_autoload_0 addr=0x02336310 name=GX_VBlankIntr
#include "include/nitro/gx/gx.h"

#pragma thumb on
unsigned int GX_VBlankIntr(int enabled)
{
    volatile unsigned short *reg = (volatile unsigned short *)0x04000004;
    unsigned int old = *reg & 8;
    if (enabled != 0) {
        *reg = *reg | 8;
    } else {
        *reg = *reg & ~8;
    }
    return old;
}
