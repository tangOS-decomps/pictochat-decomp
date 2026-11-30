// decomp: module=unk_autoload_0 addr=0x02331f54 name=OSi_ArrangeTimer
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// Timer 1 interrupt work: fires the head alarm if it is due (re-queueing a
// periodic one) and re-arms the timer for the next.
void OSi_ArrangeTimer(void)
{
    OSTick tick;
    OSAlarmHandler handler;
    OSAlarm *alarm;
    OSAlarm *next;

    reg_OS_TM1CNT_H = 0;
    (void)OS_DisableIrqMask(OS_IE_TIMER1);
    OS_IRQ_CHECK_FLAG |= OS_IE_TIMER1;

    tick = OS_GetTick();
    alarm = OSi_AlarmQueue.head;
    if (alarm == NULL)
        return;

    if (tick < alarm->fire) {
        OSi_SetTimer(alarm);
        return;
    }

    next = alarm->next;
    OSi_AlarmQueue.head = next;
    if (next == NULL)
        OSi_AlarmQueue.tail = NULL;
    else
        next->prev = NULL;

    handler = alarm->handler;
    if (!alarm->period)
        alarm->handler = NULL;
    if (handler)
        handler(alarm->arg);

    if (alarm->period > 0) {
        alarm->handler = handler;
        OSi_InsertAlarm(alarm, 0);
    }

    if (OSi_AlarmQueue.head)
        OSi_SetTimer(OSi_AlarmQueue.head);
}
