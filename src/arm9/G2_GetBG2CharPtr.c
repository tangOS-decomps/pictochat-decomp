// decomp: module=unk_autoload_0 addr=0x02336728 name=G2_GetBG2CharPtr
#include "include/nitro/gx/g2.h"

#pragma thumb on
void *G2_GetBG2CharPtr(void)
{
    volatile int *disp = (volatile int *)0x04000000;
    volatile unsigned short *dispstat = (volatile unsigned short *)0x0400000c;

    int mode = *disp & 7;
    unsigned int stat = *dispstat;

    if (mode < 5 || (stat & 0x80) == 0) {
        return (void *)((((*(volatile unsigned int *)disp & 0x07000000) >> 24) << 16) +
                        0x06000000 + (((stat & 0x3c) >> 2) << 14));
    }
    return 0;
}
