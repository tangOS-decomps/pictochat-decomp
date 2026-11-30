// decomp: module=arm7 addr=0x022d8a7c name=WlWork_StopPeriodicAlarm
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"
#include "include/wl_work_arm7.h"

// Cancels the periodic alarm (WL_WORK->alarm[0], see WlWork_SetPeriodicAlarm)
// through OS_CancelAlarm's WRAM address.

void WlWork_StopPeriodicAlarm(void)
{
    FUN_037fe090(&WL_WORK->alarm[0]);
}
