// decomp: module=arm7 addr=0x022d24b8 name=WMSP_ReplyStartConnectError
#include "include/os_wram_arm7.h"

void WMSP_ReplyStartConnectError(unsigned short a, unsigned short b, unsigned short c)
{
    unsigned short *p = FUN_037d14bc();
    p[0] = 12;
    p[1] = 1;
    p[2] = a;
    p[3] = b;
    p[7] = c;
    FUN_037d1464(p);
}
