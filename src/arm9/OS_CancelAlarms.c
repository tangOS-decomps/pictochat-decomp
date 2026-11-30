// decomp: module=unk_autoload_0 addr=0x02331ffc name=OS_CancelAlarms
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"

// Cancels every alarm carrying the tag; tag 0 means "untagged" and is ignored.
void OS_CancelAlarms(u32 tag)
{
    u32 enabled;
    OSAlarm *alarm;
    OSAlarm *next;

    if (tag == 0)
        return;

    enabled = OS_DisableInterrupts();

    for (alarm = OSi_AlarmQueue.head, next = alarm ? alarm->next : NULL;
         alarm;
         alarm = next, next = alarm ? alarm->next : NULL) {
        if (alarm->tag == tag)
            OS_CancelAlarm(alarm);
    }

    (void)OS_RestoreInterrupts(enabled);
}
