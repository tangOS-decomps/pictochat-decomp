// decomp: module=unk_autoload_0 addr=0x02328d60 name=G2S_SetWndOutsidePlane
#include "include/nitro/gx/g2.h"

void G2S_SetWndOutsidePlane(int value, BOOL flag) {
    unsigned short *reg = (unsigned short *)0x0400104a;
    unsigned int v = (*reg & ~0x3f) | value;
    if (flag != 0) {
        v |= 0x20;
    }
    *reg = (unsigned short)v;
}
