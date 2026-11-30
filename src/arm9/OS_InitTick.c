// decomp: module=unk_autoload_0 addr=0x02331c10 name=OS_InitTick
#include "include/os_tick.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Claims timer 0 and counts its overflows from now on.
void OS_InitTick(void)
{
    if (!OSi_UseTick) {
        OSi_UseTick = TRUE;
        OSi_SetTimerReserved(OS_TIMER_0);

        OSi_TickCounter = 0;
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = OSi_TICK_TIMER_CONTROL;

        OS_SetIrqFunction(OS_IE_TIMER0, OSi_CountUpTick);
        (void)OS_EnableIrqMask(OS_IE_TIMER0);

        OSi_NeedResetTimer = FALSE;
    }
}
