// decomp: module=arm7 addr=0x022c6300 name=OSi_SetTimer
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

extern void FUN_037fe118(void *arg);   // OSi_AlarmHandler (WRAM copy)

/* Programs timer 1 to fire when the alarm's tick comes due. */
void OSi_SetTimer(OSAlarm *alarm)
{
    s64 delta;
    OSTick tick = OS_GetTick();
    u16 timerCount;

    reg_OS_TM1CNT_H = 0;
    delta = (s64)(alarm->fire - tick);
    OSi_EnterTimerCallback(OS_TIMER_1, FUN_037fe118, NULL);

    if (delta < 0) {
        timerCount = (u16)~1;
    } else if (delta < 0x10000) {
        timerCount = (u16)~delta;
    } else {
        timerCount = 0;
    }
    reg_OS_TM1CNT_L = timerCount;
    reg_OS_TM1CNT_H = OSi_TICK_TIMER_CONTROL;    /* enable, IRQ, prescaler /64 */
    OS_EnableIrqMask(OS_IE_TIMER1);
}
