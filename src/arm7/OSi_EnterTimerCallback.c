// decomp: module=arm7 addr=0x022c47d4 name=OSi_EnterTimerCallback
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Installs `callback`/`arg` as the timer's interrupt callback, unmasks the
// timer interrupt and only then marks the callback live.
//
// Each field is written through the timer slice of the array rather than
// through one slot pointer: that is what puts each field's address in the
// pool as its own relocated word and lets the shared `timerNo * 12` sit in
// the index register of all three stores.

void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg)
{
    OSi_TimerCallbackInfo[timerNo].func = callback;
    OSi_TimerCallbackInfo[timerNo].arg = arg;
    (void)OS_EnableIrqMask((OSIrqMask)(1 << (OS_IE_TIMER0_SHIFT + timerNo)));
    OSi_TimerCallbackInfo[timerNo].enable = TRUE;
}
