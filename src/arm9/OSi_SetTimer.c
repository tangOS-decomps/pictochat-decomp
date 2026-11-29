// decomp: module=unk_autoload_0 addr=0x02331d1c name=OSi_SetTimer
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Points timer 1 at the alarm's fire time (at most one timer period ahead;
// the handler re-arms it for the rest).
void OSi_SetTimer(OSAlarm *alarm)
{
    s64 delta;
    OSTick tick = OS_GetTick();
    u16 timerCount;

    reg_OS_TM1CNT_H = 0;
    delta = (s64)(alarm->fire - tick);

    OSi_EnterTimerCallback(OS_TIMER_1, OSi_AlarmHandler, NULL);

    if (delta < 0)
        timerCount = (u16)~1;
    else if (delta < 0x10000)
        timerCount = (u16)~delta;
    else
        timerCount = 0;

    reg_OS_TM1CNT_L = timerCount;
    reg_OS_TM1CNT_H = OSi_TICK_TIMER_CONTROL;
    (void)OS_EnableIrqMask(OS_IE_TIMER1);
}
