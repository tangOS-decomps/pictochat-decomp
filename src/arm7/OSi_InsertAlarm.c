// decomp: module=arm7 addr=0x022c63f0 name=OSi_InsertAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

// Arms one alarm and links it into the alarm queue, which is kept sorted by
// fire time. For a periodic alarm (non-zero period) the caller's `fire` is
// DISCARDED and replaced by the alarm's own start stamp, rolled forward by
// whole periods if that stamp has already gone by - that roll-forward is the
// 64-bit divide plus the umull/mla widening multiply. Overwriting the
// parameter is what lets mwcc keep `fire` and the alarm->start temp in the
// same r7:r6 pair. The list walk inserts before the first alarm the new one
// is due ahead of, using the wrap-safe signed test on the 64-bit difference;
// if it lands at the head (or the list was empty) OSi_SetTimer reprograms
// the hardware.

void OSi_InsertAlarm(OSAlarm *alarm, OSTick fire)
{
    OSAlarm *cur;
    OSAlarm *last;

    if (alarm->period != 0) {
        OSTick now = OS_GetTick();
        fire = alarm->start;
        if (fire < now) {
            fire = fire + alarm->period * ((now - fire) / alarm->period + 1);
        }
    }

    alarm->fire = fire;

    cur = OSi_AlarmQueue.head;
    while (cur != NULL) {
        if ((s64)(fire - cur->fire) < 0) {
            alarm->prev = cur->prev;
            cur->prev = alarm;
            alarm->next = cur;
            if (alarm->prev != NULL) {
                alarm->prev->next = alarm;
            } else {
                OSi_AlarmQueue.head = alarm;
                OSi_SetTimer(alarm);
            }
            return;
        }
        cur = cur->next;
    }

    alarm->next = NULL;
    last = OSi_AlarmQueue.tail;
    OSi_AlarmQueue.tail = alarm;
    alarm->prev = last;
    if (last != NULL) {
        last->next = alarm;
    } else {
        OSi_AlarmQueue.tail = alarm;
        OSi_AlarmQueue.head = alarm;
        OSi_SetTimer(alarm);
    }
}
