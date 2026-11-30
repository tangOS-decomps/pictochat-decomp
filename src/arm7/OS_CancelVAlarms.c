// decomp: module=arm7 addr=0x022c6ac4 name=OS_CancelVAlarms
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/valarm.h"

// Cancels every V-alarm carrying `tag`. A zero tag is a caller error.
void OS_CancelVAlarms(u32 tag)
{
    OSVAlarm *alarm;
    OSVAlarm *next;
    u32 state;

    state = OS_DisableInterrupts();
    if (tag == 0) {
        OS_Terminate();
    }

    alarm = OSi_VAlarmQueue.head;
    next = alarm != NULL ? alarm->next : NULL;
    while (alarm != NULL) {
        if (alarm->tag == tag) {
            OS_CancelVAlarm(alarm);
        }
        alarm = next;
        next = alarm != NULL ? alarm->next : NULL;
    }

    OS_RestoreInterrupts(state);
}
