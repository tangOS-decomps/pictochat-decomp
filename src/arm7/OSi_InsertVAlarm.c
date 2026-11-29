// decomp: module=arm7 addr=0x022c67e8 name=OSi_InsertVAlarm
// flags: -O4,s -noThumb

// Sorted insert into the V-alarm queue. The sort key is the frame count,
// tie-broken by the (signed) line.  Whenever the node lands
// at the head the hardware compare line is reprogrammed via OSi_SetVCountTimer.
// NOTE: verify with --size 0xa4, not funcs.json's 0xa0 - the stated size
// excludes this function's own trailing pool word.
#include "include/nitro/os/valarm.h"

void OSi_InsertVAlarm(OSVAlarm *n)
{
    OSVAlarm *p;
    OSVAlarm *prev;

    for (p = OSi_VAlarmQueue.head; p != NULL; p = p->next) {
        if (p->frame < n->frame) {
            continue;
        }
        if (p->frame == n->frame && p->fire <= n->fire) {
            continue;
        }

        prev = p->prev;
        n->prev = prev;
        n->next = p;
        p->prev = n;
        if (prev != NULL) {
            prev->next = n;
        } else {
            OSi_VAlarmQueue.head = n;
            OSi_SetVCountTimer(n);
        }
        return;
    }

    prev = OSi_VAlarmQueue.tail;
    n->prev = prev;
    n->next = NULL;
    OSi_VAlarmQueue.tail = n;
    if (prev != NULL) {
        prev->next = n;
    } else {
        OSi_VAlarmQueue.head = n;
        OSi_SetVCountTimer(n);
    }
}
