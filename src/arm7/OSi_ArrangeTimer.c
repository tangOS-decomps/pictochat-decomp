// decomp: module=arm7 addr=0x022c6698 name=OSi_ArrangeTimer
// flags: -O4,s -noThumb
// size: 0xf4 - the nominal 0xe8 excludes the three trailing pool words
// (0x04000106, 0x0380fff8, 0x03805200).
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// The timer-1 alarm interrupt handler. Stops TM1, masks and re-flags the
// timer-1 IRQ, then pops the head of the alarm queue if it is due: unlinks it,
// clears its handler when it is a one-shot, runs the handler, re-inserts it
// when it is periodic, and finally re-arms the hardware timer for whatever is
// now at the head. If the head is not due yet the timer is simply re-armed.
//
// `fire` and `period` are 64-bit ticks, which is what produces the paired
// `cmp hi / cmpeq lo` sequences.

void OSi_ArrangeTimer(void)
{
    OSAlarm *alarm;
    OSAlarm *next;
    OSAlarmHandler handler;
    OSTick tick;

    reg_OS_TM1CNT_H = 0;
    OS_DisableIrqMask(OS_IE_TIMER1);
    OS_IRQ_CHECK_FLAG |= OS_IE_TIMER1;
    tick = OS_GetTick();

    alarm = OSi_AlarmQueue.head;
    if (alarm == NULL) {
        return;
    }

    if (tick < alarm->fire) {
        OSi_SetTimer(alarm);
        return;
    }

    next = alarm->next;
    OSi_AlarmQueue.head = next;
    if (next == NULL) {
        OSi_AlarmQueue.tail = NULL;
    } else {
        next->prev = NULL;
    }

    handler = alarm->handler;
    if (alarm->period == 0) {
        alarm->handler = NULL;
    }

    if (handler != NULL) {
        handler(alarm->arg);
    }

    if (alarm->period != 0) {
        alarm->handler = handler;
        OSi_InsertAlarm(alarm, 0);
    }

    if (OSi_AlarmQueue.head != NULL) {
        OSi_SetTimer(OSi_AlarmQueue.head);
    }
}
