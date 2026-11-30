// decomp: module=arm7 addr=0x022d8984 name=WlWork_CreateAlarms
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Sets up the three OS alarms of the ARM7 state block (+0x608, +0x634 and
// +0x660, 0x2c bytes each). If the OS alarm system is not running yet it only
// latches error bit 6 in the status halfword at +0x33e.

void WlWork_CreateAlarms(void)
{
    int base = *(int *)0x0380fff4;

    if (FUN_037cabb0() == 0) {
        *(unsigned short *)(base + 0x33e) |= 0x40;
    } else {
        FUN_037cabc0((void *)(base + 0x608));
        FUN_037cabc0((void *)(base + 0x634));
        FUN_037cabc0((void *)(base + 0x660));
    }
}
