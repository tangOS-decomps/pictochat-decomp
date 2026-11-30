// decomp: module=arm7 addr=0x022c6600 name=OS_CancelAlarm
// flags: -O4,s -noThumb
// NOTE: verify with --size 0x88, not the nominal 0x84 - the stated size
// excludes this function's own trailing 1-word literal pool.
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Takes `alarm` out of the alarm queue under an interrupt-disabled critical
// section, then clears its handler (the "is set" marker) and its period.
// An alarm with no handler is not queued; that path just re-enables
// interrupts and leaves. When the cancelled alarm was the queue head and a
// successor exists, the hardware timer is re-armed for the new head.

void OS_CancelAlarm(OSAlarm *alarm)
{
    u32 enabled = OS_DisableInterrupts();

    if (alarm->handler == NULL) {
        OS_RestoreInterrupts(enabled);
    } else {
        OSAlarm *next = alarm->next;

        if (next == NULL) {
            OSi_AlarmQueue.tail = alarm->prev;
        } else {
            next->prev = alarm->prev;
        }

        if (alarm->prev != NULL) {
            alarm->prev->next = next;
        } else {
            OSi_AlarmQueue.head = next;
            if (next != NULL) {
                OSi_SetTimer(next);
            }
        }

        alarm->handler = NULL;
        alarm->period = 0;
        OS_RestoreInterrupts(enabled);
    }
}
