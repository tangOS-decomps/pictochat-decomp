// decomp: module=arm7 addr=0x022d89f8 name=WlWork_SetPeriodicAlarm
// flags: -O4,s -noThumb
#include "include/os_wram_arm7.h"
#include "include/wl_work_arm7.h"

// Restarts the periodic alarm (WL_WORK->alarm[0]): cancels it, then fires `handler`
// every `ms` milliseconds starting one period from now.

// Milliseconds to timer ticks: the DS system clock divided by the /64
// prescaler is 0x82ea/64 ticks per millisecond.
#define TICKS_PER_MSEC_NUM 0x82ea

#pragma opt_propagation off

void WlWork_SetPeriodicAlarm(unsigned int ms, OSAlarmHandler handler)
{
    unsigned int mul;
    unsigned int period;
    OSTick start;

    FUN_037cade0(&WL_WORK->alarm[0]);
    mul = TICKS_PER_MSEC_NUM;
    period = ((unsigned long long)ms * mul) >> 6;
    start = FUN_037caa3c() + period;
    FUN_037cad6c(&WL_WORK->alarm[0], start, period, handler, NULL);
}
