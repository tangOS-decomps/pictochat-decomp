// decomp: module=arm7 addr=0x022c61f4 name=OSi_CountUpTick
// flags: -O4,s -noThumb
#include "include/nitro/os/tick.h"

// Timer 0 overflow handler: bumps the tick counter, restarts the timer when asked,
// and re-arms itself.

extern void FUN_037fc264(u32 timerNo, void (*callback)(void *), void *arg); /* OSi_EnterTimerCallback (WRAM copy) */
extern void FUN_037fdc84(void *arg);  /* this function (WRAM copy) */

void OSi_CountUpTick(void)
{
    OSi_TickCounter++;
    if (OSi_NeedResetTimer) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = OSi_TICK_TIMER_CONTROL;
        OSi_NeedResetTimer = FALSE;
    }
    FUN_037fc264(OS_TIMER_0, FUN_037fdc84, 0);
}
