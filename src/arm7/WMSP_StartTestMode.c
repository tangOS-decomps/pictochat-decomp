// decomp: module=arm7 addr=0x022d378c name=WMSP_StartTestMode
// flags: -noThumb
#include "include/os_wram_arm7.h"

// Posts a type-0x1a, length-4 message into the buffer returned by the external
// allocator at 0x037d14bc and sends it.

void WMSP_StartTestMode(void)
{
    unsigned short *p = FUN_037d14bc();
    p[0] = 0x1a;
    p[1] = 4;
    FUN_037d1464(p);
}
