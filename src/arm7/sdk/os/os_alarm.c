// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"
#include "include/os_wram_arm7.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/system.h"

/* Programs timer 1 to fire when the alarm's tick comes due. */
void OSi_SetTimer(OSAlarm *alarm)
{
    s64 delta;
    OSTick tick = OS_GetTick();
    u16 timerCount;

    reg_OS_TM1CNT_H = 0;
    delta = (s64)(alarm->fire - tick);
    OSi_EnterTimerCallback(OS_TIMER_1, FUN_037fe118, NULL);

    if (delta < 0) {
        timerCount = (u16)~1;
    } else if (delta < 0x10000) {
        timerCount = (u16)~delta;
    } else {
        timerCount = 0;
    }
    reg_OS_TM1CNT_L = timerCount;
    reg_OS_TM1CNT_H = OSi_TICK_TIMER_CONTROL;    /* enable, IRQ, prescaler /64 */
    OS_EnableIrqMask(OS_IE_TIMER1);
}

// One-shot bring-up of the alarm system: marks it started, reserves timer 1,
// empties the alarm queue and masks the timer-1 IRQ until an alarm is set.
//
// Two spellings are load-bearing here. The statics have to be reached through
// a local pointer holding the raw address - the extern symbol, or the address
// used inline at each field, colours the base/value registers the other way
// round. And `-O4,s` is what makes the guard branch to the shared epilogue;
// under any `,p` level mwcc inlines a `popne`/`bxne` return instead.

void OS_InitAlarm(void)
{
    OSAlarmStatics *p = (OSAlarmStatics *)0x03805200;

    if (p->useAlarm == 0) {
        p->useAlarm = 1;
        OSi_SetTimerReserved(OS_TIMER_1);
        p->alarmQueue.head = NULL;
        p->alarmQueue.tail = NULL;
        OS_DisableIrqMask(OS_IE_TIMER1);
    }
}

BOOL OS_IsAlarmAvailable(void)
{
    return OSi_UseAlarm;
}

void OS_CreateAlarm(OSAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
}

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

//
// Arms an alarm block: rejects a null or already-armed block, then under the
// usual interrupt-off critical section publishes the handler/user argument and
// links the block in at `tick` ticks past the current tick count.
// The 64-bit `tick` rides in r1:r2 (APCS does not even-align long long), and
// OS_GetTick hands its 64-bit result back in r0:r1.
//
// NOTE: OS_Terminate is called here with no argument set up; src/arm7/
// FUN_022c4914.c declares it as taking an unsigned short.  This call site only
// reproduces with a (void) declaration.

void OS_SetAlarm(OSAlarm *alarm, OSTick tick, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    enabled = OS_DisableInterrupts();
    alarm->period = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, tick + OS_GetTick());
    OS_RestoreInterrupts(enabled);
}

void OS_SetPeriodicAlarm(OSAlarm *alarm, OSTick start, OSTick period, OSAlarmHandler handler, void *arg)
{
    u32 enabled;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }
    enabled = OS_DisableInterrupts();
    alarm->period = period;
    alarm->start = start;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, 0);
    OS_RestoreInterrupts(enabled);
}

// NOTE: verify with --size 0x88, not the nominal 0x84 - the stated size
// excludes this function's own trailing 1-word literal pool.

// Takes `alarm` out of the alarm queue under an interrupt-disabled critical
// section, then clears its handler (the "is set" marker) and its period.
// An alarm with no handler is not queued; that path just re-enables
// interrupts and leaves. When the cancelled alarm was the queue head and a
// successor exists, the hardware timer is re-armed for the new head.

void OS_CancelAlarm(OSAlarm *alarm)
{
    u32 enabled = OS_DisableInterrupts();

    if (alarm->handler == NULL) {
        OS_RestoreInterrupts(enabled);
    } else {
        OSAlarm *next = alarm->next;

        if (next == NULL) {
            OSi_AlarmQueue.tail = alarm->prev;
        } else {
            next->prev = alarm->prev;
        }

        if (alarm->prev != NULL) {
            alarm->prev->next = next;
        } else {
            OSi_AlarmQueue.head = next;
            if (next != NULL) {
                OSi_SetTimer(next);
            }
        }

        alarm->handler = NULL;
        alarm->period = 0;
        OS_RestoreInterrupts(enabled);
    }
}

// HAND-ASM: timer 1 interrupt entry for the alarm system.

asm void OSi_AlarmHandler(void *arg)
{
        stmfd   sp!, {r0, lr}
        bl      OSi_ArrangeTimer
        ldmfd   sp!, {r0, lr}
        bx      lr
}

// size: 0xf4 - the nominal 0xe8 excludes the three trailing pool words
// (0x04000106, 0x0380fff8, 0x03805200).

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
