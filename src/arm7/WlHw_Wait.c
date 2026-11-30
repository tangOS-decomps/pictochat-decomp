// decomp: module=arm7 addr=0x022d89e4 name=WlHw_Wait
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"

// Waits `usec` microseconds through WlAlarm_WaitUsec (0x037fb664) with the
// handler at 0x0230bc88; the radio bring-up code calls it with 5000 and 1500
// between register writes.
void WlHw_Wait(u32 usec)
{
    FUN_037fb664(usec, FUN_0230bc88);
}
