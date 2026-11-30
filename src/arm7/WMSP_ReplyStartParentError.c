// decomp: module=arm7 addr=0x022d12e4 name=WMSP_ReplyStartParentError
#include "include/os_wram_arm7.h"

void WMSP_ReplyStartParentError(unsigned short a, unsigned short b)
{
    unsigned short *p = FUN_037d14bc();
    p[0] = 8;
    p[1] = 1;
    p[4] = 0;
    p[2] = a;
    p[3] = b;
    FUN_037d1464(p);
}
