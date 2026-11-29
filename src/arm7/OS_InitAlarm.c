// decomp: module=arm7 addr=0x022c638c name=OS_InitAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// One-shot bring-up of the alarm system: marks it started, reserves timer 1,
// empties the alarm queue and masks the timer-1 IRQ until an alarm is set.
//
// Two spellings are load-bearing here. The statics have to be reached through
// a local pointer holding the raw address - the extern symbol, or the address
// used inline at each field, colours the base/value registers the other way
// round. And `-O4,s` is what makes the guard branch to the shared epilogue;
// under any `,p` level mwcc inlines a `popne`/`bxne` return instead.

void OS_InitAlarm(void)
{
    OSAlarmStatics *p = (OSAlarmStatics *)0x03805200;

    if (p->useAlarm == 0) {
        p->useAlarm = 1;
        OSi_SetTimerReserved(OS_TIMER_1);
        p->alarmQueue.head = NULL;
        p->alarmQueue.tail = NULL;
        OS_DisableIrqMask(OS_IE_TIMER1);
    }
}
