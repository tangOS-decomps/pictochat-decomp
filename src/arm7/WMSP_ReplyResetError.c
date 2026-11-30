// flags: -noThumb
#include "include/os_wram_arm7.h"

void WMSP_ReplyResetError(unsigned short a, unsigned short b)
{
    unsigned short *p = FUN_037d14bc();
    p[0] = 1;
    p[1] = 1;
    p[2] = a;
    p[3] = b;
    FUN_037d1464(p);
}
