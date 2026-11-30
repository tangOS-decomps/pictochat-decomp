// decomp: module=arm7 addr=0x022d8b1c name=WlWork_SetAlarm
// flags: -noThumb
#include "include/os_wram_arm7.h"
#include "include/wl_work_arm7.h"

// Restarts the shared alarm (WL_WORK->alarm[1]): cancels whatever was pending and re-arms it for
// the given delay, converted from milliseconds to ticks, with the supplied
// handler and a null user argument.

// Milliseconds to timer ticks: the DS system clock divided by the /64
// prescaler is 0x82ea/64 ticks per millisecond.
#define TICKS_PER_MSEC_NUM 0x82ea

#pragma opt_propagation off

void WlWork_SetAlarm(unsigned int ms, OSAlarmHandler handler) {
    unsigned int mul;
    FUN_037cade0(&WL_WORK->alarm[1]);
    mul = TICKS_PER_MSEC_NUM;
    FUN_037cacfc(&WL_WORK->alarm[1],
                 ((unsigned long long)ms * mul) >> 6, handler, NULL);
}
