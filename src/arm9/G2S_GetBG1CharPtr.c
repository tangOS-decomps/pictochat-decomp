// decomp: module=unk_autoload_0 addr=0x02336710 name=G2S_GetBG1CharPtr
#include "include/nitro/gx/g2.h"

void *G2S_GetBG1CharPtr(void) {
    unsigned short val = *(unsigned short *)0x0400100a;
    int field = (val & 0x3c) >> 2;
    return (void *)((field << 14) + 0x06200000);
}
