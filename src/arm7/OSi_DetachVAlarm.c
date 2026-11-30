// decomp: module=arm7 addr=0x022c688c name=OSi_DetachVAlarm
// flags: -O4,s -noThumb
// Unlinks a node from a doubly linked list whose head/tail live at
// 0x03805218 / 0x0380521c (base 0x0380520c, fields +0xc / +0x10).
// Node layout: prev at +0x14, next at +0x18.  A null node is ignored.
// NOTE: verify with --size 0x38, not funcs.json's 0x34 - the stated size
// excludes this function's own trailing pool word.
#include "include/nitro/os/valarm.h"

void OSi_DetachVAlarm(OSVAlarm *alarm)
{
    OSVAlarm *prev;
    OSVAlarm *next;

    if (alarm == NULL) {
        return;
    }
    next = alarm->next;
    prev = alarm->prev;
    if (next != NULL) {
        next->prev = prev;
    } else {
        OSi_VAlarmQueue.tail = prev;
    }
    if (prev != NULL) {
        prev->next = next;
    } else {
        OSi_VAlarmQueue.head = next;
    }
}
