// decomp: module=arm7 addr=0x022c6168 name=OS_InitTick
// flags: -O4,s -noThumb
// size: 0x7c - 0x70 of code plus three trailing pool words.
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// One-shot start of the tick counter: reserves hardware timer 0, clears the
// 64-bit overflow count, restarts the timer with its overflow interrupt
// (prescaler /64) and installs OSi_CountUpTick as the timer-0 IRQ handler.

extern void FUN_037fdc84(void);   /* OSi_CountUpTick (WRAM copy) */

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
