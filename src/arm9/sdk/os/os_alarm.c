// flags: -O4,p
#include "include/os_alarm.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"
#include "include/nitro/os/system.h"

// Points timer 1 at the alarm's fire time (at most one timer period ahead;
// the handler re-arms it for the rest).
void OSi_SetTimer(OSAlarm *alarm)
{
    s64 delta;
    OSTick tick = OS_GetTick();
    u16 timerCount;

    reg_OS_TM1CNT_H = 0;
    delta = (s64)(alarm->fire - tick);

    OSi_EnterTimerCallback(OS_TIMER_1, OSi_AlarmHandler, NULL);

    if (delta < 0)
        timerCount = (u16)~1;
    else if (delta < 0x10000)
        timerCount = (u16)~delta;
    else
        timerCount = 0;

    reg_OS_TM1CNT_L = timerCount;
    reg_OS_TM1CNT_H = OSi_TICK_TIMER_CONTROL;
    (void)OS_EnableIrqMask(OS_IE_TIMER1);
}

void OS_InitAlarm(void)
{
    if (!OSi_UseAlarm) {
        OSi_UseAlarm = TRUE;
        OSi_SetTimerReserved(OS_TIMER_1);
        OSi_AlarmQueue.head = NULL;
        OSi_AlarmQueue.tail = NULL;
        (void)OS_DisableIrqMask(OS_IE_TIMER1);
    }
}

// Releases timer 1; alarms stop firing.
void OS_EndAlarm(void)
{
    u32 enabled = OS_DisableInterrupts();

    if (OSi_UseAlarm) {
        OSi_UnsetTimerReserved(OS_TIMER_1);
        OSi_UseAlarm = FALSE;
    }
    (void)OS_RestoreInterrupts(enabled);
}

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}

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

// One-shot alarm: handler(arg) runs tick ticks from now.
void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    // A missing or already armed alarm is a fatal error.
    if (alarm == NULL || alarm->handler != NULL)
        OSi_TerminateAfterExitHook();

    enabled = OS_DisableInterrupts();

    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());

    (void)OS_RestoreInterrupts(enabled);
}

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

#pragma push
#pragma thumb off

// Timer 1 IRQ: fire the due alarms and re-arm the timer.
asm void OSi_AlarmHandler(void *arg)
{
    stmfd sp!, {r0, lr}
    bl OSi_ArrangeTimer
    ldmfd sp!, {r0, lr}
    bx lr
}

#pragma thumb on
#pragma pop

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

void OS_SetAlarmTag(OSAlarm *alarm, u32 tag)
{
    alarm->tag = tag;
}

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
