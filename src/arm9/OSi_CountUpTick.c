// decomp: module=unk_autoload_0 addr=0x02331c68 name=OSi_CountUpTick
#include "include/os_tick.h"
#include "include/nitro/os/tick.h"

// Timer 0 overflow handler: count it, restart the timer if OS_SetTick asked
// for it, and re-arm itself.
void OSi_CountUpTick(void)
{
    OSi_TickCounter++;

    if (OSi_NeedResetTimer) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = OSi_TICK_TIMER_CONTROL;
        OSi_NeedResetTimer = FALSE;
    }

    OSi_EnterTimerCallback(OS_TIMER_0, (void (*)(void *))OSi_CountUpTick, 0);
}
