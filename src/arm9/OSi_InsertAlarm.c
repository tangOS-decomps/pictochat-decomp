// decomp: module=unk_autoload_0 addr=0x02331ddc name=OSi_InsertAlarm
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

// Puts the alarm into the queue by fire time. A periodic alarm fires at the
// first multiple of its period after now; a new head re-arms timer 1.
void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire)
{
    OSAlarm *prev;
    OSAlarm *next;

    if (alarm->period > 0) {
        OSTick tick = OS_GetTick();

        fire = alarm->start;
        if (alarm->start < tick)
            fire += alarm->period * ((tick - alarm->start) / alarm->period + 1);
    }

    alarm->fire = fire;

    for (next = OSi_AlarmQueue.head; next; next = next->next) {
        if ((s64)(fire - next->fire) >= 0)
            continue;

        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev) {
            prev->next = alarm;
        } else {
            OSi_AlarmQueue.head = alarm;
            OSi_SetTimer(alarm);
        }
        return;
    }

    alarm->next = NULL;
    prev = OSi_AlarmQueue.tail;
    OSi_AlarmQueue.tail = alarm;
    alarm->prev = prev;
    if (prev) {
        prev->next = alarm;
    } else {
        OSi_AlarmQueue.head = OSi_AlarmQueue.tail = alarm;
        OSi_SetTimer(alarm);
    }
}
