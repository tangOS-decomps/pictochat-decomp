// decomp: module=unk_autoload_0 addr=0x02331ef0 name=OS_CancelAlarm
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

void OS_CancelAlarm(OSAlarm *alarm)
{
    u32 enabled = OS_DisableInterrupts();
    OSAlarm *next;

    if (alarm->handler == NULL) {
        (void)OS_RestoreInterrupts(enabled);
        return;
    }

    next = alarm->next;
    if (next == NULL)
        OSi_AlarmQueue.tail = alarm->prev;
    else
        next->prev = alarm->prev;

    if (alarm->prev) {
        alarm->prev->next = next;
    } else {
        OSi_AlarmQueue.head = next;
        if (next)
            OSi_SetTimer(next);
    }

    alarm->handler = NULL;
    alarm->period = 0;

    (void)OS_RestoreInterrupts(enabled);
}
