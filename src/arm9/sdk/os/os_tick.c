// flags: -O4,p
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

int OS_IsTickAvailable(void)
{
    return OSi_UseTick;
}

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

// Ticks since OS_InitTick: the overflow count in the high 48 bits and the
// live timer 0 count in the low 16.
OSTick OS_GetTick(void)
{
    vu16 countL;
    vu64 countH;
    u32 enabled = OS_DisableInterrupts();

    *(u16 *)&countL = reg_OS_TM0CNT_L;
    countH = OSi_TickCounter & 0x0000ffffffffffffULL;

    // The timer wrapped but its interrupt has not run yet.
    if ((reg_OS_IF & OS_IE_TIMER0) && !(countL & 0x8000))
        countH++;

    (void)OS_RestoreInterrupts(enabled);
    return (countH << 16) | countL;
}
