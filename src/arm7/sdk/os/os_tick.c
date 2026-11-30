// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"
#include "include/os_wram_arm7.h"

// size: 0x7c - 0x70 of code plus three trailing pool words.

// One-shot start of the tick counter: reserves hardware timer 0, clears the
// 64-bit overflow count, restarts the timer with its overflow interrupt
// (prescaler /64) and installs OSi_CountUpTick as the timer-0 IRQ handler.

void OS_InitTick(void)
{
    if (OSi_UseTick) {
        return;
    }

    OSi_UseTick = TRUE;
    OSi_SetTimerReserved(OS_TIMER_0);

    OSi_TickCounter = 0;

    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = OSi_TICK_TIMER_CONTROL;

    OS_SetIrqFunction(OS_IE_TIMER0, FUN_037fdc84);
    OS_EnableIrqMask(OS_IE_TIMER0);

    OSi_NeedResetTimer = FALSE;
}

int OS_IsTickAvailable(void)
{
    return OSi_UseTick;
}

// Timer 0 overflow handler: bumps the tick counter, restarts the timer when asked,
// and re-arms itself.

void OSi_CountUpTick(void)
{
    OSi_TickCounter++;
    if (OSi_NeedResetTimer) {
        reg_OS_TM0CNT_H = 0;
        reg_OS_TM0CNT_L = 0;
        reg_OS_TM0CNT_H = OSi_TICK_TIMER_CONTROL;
        OSi_NeedResetTimer = FALSE;
    }
    FUN_037fc264(OS_TIMER_0, (void (*)(void *))FUN_037fdc84, 0);
}

// The tick is the 48-bit timer-0 overflow count (OSi_TickCounter) above the
// live 16-bit timer value.

OSTick OS_GetTick(void)
{
    int enabled = OS_DisableInterrupts();
    volatile u16 countL;
    volatile OSTick countH;

    countL = reg_OS_TM0CNT_L;
    countH = OSi_TickCounter & 0xffffffffffffULL;

    /* An overflow that is raised but not yet serviced still counts. */
    if ((reg_OS_IF & OS_IE_TIMER0) && !(countL & 0x8000)) {
        countH++;
    }
    OS_RestoreInterrupts(enabled);
    return (countH << 16) | countL;
}
