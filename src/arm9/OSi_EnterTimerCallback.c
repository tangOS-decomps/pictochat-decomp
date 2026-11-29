// decomp: module=unk_autoload_0 addr=0x02330784 name=OSi_EnterTimerCallback
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

#define OS_IE_TIMER0_SHIFT 3

// The timer entries follow the four DMA entries.
#define OSi_TimerCallbackInfo (&OSi_IrqCallbackInfo[4])

void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg)
{
    OSi_TimerCallbackInfo[timerNo].func = callback;
    OSi_TimerCallbackInfo[timerNo].arg = arg;
    (void)OS_EnableIrqMask((OSIrqMask)(1 << (OS_IE_TIMER0_SHIFT + timerNo)));
    OSi_TimerCallbackInfo[timerNo].enable = TRUE;
}
