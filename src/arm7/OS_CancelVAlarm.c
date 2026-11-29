// decomp: module=arm7 addr=0x022c6a78 name=OS_CancelVAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/valarm.h"

// Marks the alarm cancelled under an interrupt-disabled critical section; if
// it is still set (handler installed) it is unlinked from the V-alarm queue
// through OSi_DetachVAlarm and its handler cleared.

void OS_CancelVAlarm(OSVAlarm *alarm)
{
    u32 state = OS_DisableInterrupts();

    alarm->canceled = TRUE;
    if (alarm->handler == NULL) {
        OS_RestoreInterrupts(state);
    } else {
        OSi_DetachVAlarm(alarm);
        alarm->handler = NULL;
        OS_RestoreInterrupts(state);
    }
}
