// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/valarm.h"
#include "include/nitro/os/system.h"
#include "include/os_wram_arm7.h"
#include "include/os_valarm.h"

// One-shot bring-up of the V-alarm system: marks it started, empties the
// queue, masks the V-count IRQ and clears the frame counters.

void OS_InitVAlarm(void)
{
    if (OSi_UseVAlarm == 0) {
        OSi_UseVAlarm = 1;
        OSi_VAlarmQueue.head = NULL;
        OSi_VAlarmQueue.tail = NULL;
        OS_DisableIrqMask(OS_IE_V_COUNT);
        OSi_VFrameCount = 0;
        OSi_PreviousVCount = 0;
    }
}

BOOL OS_IsVAlarmAvailable(void)
{
    return OSi_UseVAlarm;
}

// Sorted insert into the V-alarm queue. The sort key is the frame count,
// tie-broken by the (signed) line.  Whenever the node lands
// at the head the hardware compare line is reprogrammed via OSi_SetVCountTimer.
// NOTE: verify with --size 0xa4, not funcs.json's 0xa0 - the stated size
// excludes this function's own trailing pool word.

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

// Unlinks a node from a doubly linked list whose head/tail live at
// 0x03805218 / 0x0380521c (base 0x0380520c, fields +0xc / +0x10).
// Node layout: prev at +0x14, next at +0x18.  A null node is ignored.
// NOTE: verify with --size 0x38, not funcs.json's 0x34 - the stated size
// excludes this function's own trailing pool word.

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

void OS_CreateVAlarm(OSVAlarm *alarm)
{
    alarm->handler = NULL;
    alarm->tag = 0;
    alarm->finish = FALSE;
}

// Arms an alarm block: samples VCOUNT, converts it to a wrap count via
// OSi_UpdateVFrame (bumping by one when the requested scanline has already gone
// past this frame), records the period/handler/argument and hands the block to
// the scheduler at OSi_InsertVAlarm.  Runs with interrupts masked throughout, and
// traps through OS_Terminate if the block is null or still linked.

void OS_SetVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg)
{
    u32 state = OS_DisableInterrupts();
    s32 vcount;
    s32 frame;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    vcount = reg_GX_VCOUNT;
    frame = OSi_UpdateVFrame(vcount);
    alarm->period = FALSE;
    alarm->fire = count;
    if (count <= vcount) {
        frame = frame + 1;
    }
    alarm->frame = frame;
    alarm->delay = delay;
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->canceled = FALSE;
    OSi_InsertVAlarm(alarm);
    OS_RestoreInterrupts(state);
}

// Fills in an alarm descriptor and queues it.  Runs with interrupts masked.
// The tick stamp comes from OSi_UpdateVFrame fed with the live VCOUNT; if the
// requested scanline has already gone past this frame the stamp is bumped to
// the next one.  A null descriptor, or one that is still armed, trips
// OS_Terminate.
// NOTE: verify with --size 0x90, not funcs.json's 0x8c - the stated size
// excludes this function's own trailing pool word.

void OS_SetPeriodicVAlarm(OSVAlarm *alarm, s16 count, s16 delay, OSVAlarmHandler handler, void *arg)
{
    u32 state = OS_DisableInterrupts();
    s32 vcount;
    s32 frame;

    if (alarm == NULL || alarm->handler != NULL) {
        OS_Terminate();
    }

    vcount = reg_GX_VCOUNT;
    frame = OSi_UpdateVFrame(vcount);

    alarm->period = TRUE;
    alarm->fire = count;
    if (count <= vcount) {
        frame = frame + 1;
    }
    alarm->frame = frame;
    alarm->delay = delay;
    alarm->handler = handler;
    alarm->arg = arg;
    alarm->canceled = FALSE;

    OSi_InsertVAlarm(alarm);
    OS_RestoreInterrupts(state);
}

// Installs the V-count-match IRQ handler at 0x037fe5c8, programs the 9-bit
// compare line from the caller's descriptor (+0x10) into REG_DISPSTAT's split
// LYC field (bits 15..8 plus bit 7), enables the V-count IRQ (bit 0x20) and
// unmasks IRQ source 4.

void OSi_SetVCountTimer(OSVAlarm *alarm)
{
    OS_SetIrqFunction(OS_IE_V_COUNT, FUN_037fe5c8);
    reg_GX_DISPSTAT =
        (reg_GX_DISPSTAT & 0x3f) |
        ((alarm->fire & 0xff) << 8) | ((alarm->fire & 0x100) >> 1);
    reg_GX_DISPSTAT |= REG_GX_DISPSTAT_VQI_MASK;
    OS_EnableIrqMask(OS_IE_V_COUNT);
}

void OS_SetVAlarmTag(OSVAlarm *alarm, u32 tag)
{
    if (tag == 0)
        OS_Terminate();
    if (alarm != NULL)
        alarm->tag = tag;
}

// Marks the alarm cancelled under an interrupt-disabled critical section; if
// it is still set (handler installed) it is unlinked from the V-alarm queue
// through OSi_DetachVAlarm and its handler cleared.

void OS_CancelVAlarm(OSVAlarm *alarm)
{
    u32 state = OS_DisableInterrupts();

    alarm->canceled = TRUE;
    if (alarm->handler == NULL) {
        OS_RestoreInterrupts(state);
    } else {
        OSi_DetachVAlarm(alarm);
        alarm->handler = NULL;
        OS_RestoreInterrupts(state);
    }
}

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

// size: 0x1b0 - 0x1a0 of code plus the four trailing pool words (0x04000004,
// 0x0380fff8, 0x04000006 and 0x0380520c).

// The V-count alarm service routine. It turns the compare interrupt off, marks
// the pending bit in the word at 0x0380fff8, folds the current REG_DISPSTAT
// compare line back into a scanline number and feeds line-1 to the wrap
// counter. It then walks the alarm list at 0x0380520c from the head: an entry
// still in the future (wrap count, then scanline) is simply re-armed and the
// routine returns unless the hardware raced past it; an entry that is due, or
// overdue by no more than its slack at +0x12, is unlinked and fired; an entry
// overdue by more is unlinked and rescheduled for the next wrap.
//
// The two globals have to be spelled differently: 0x0380fff8 as a literal
// address (a symbol there rotates the r0/r1 pair in the prologue), 0x0380520c
// as a symbol (a literal lets the compiler fold the +8 field offset into the
// pool word and load 0x03805214 instead).

void OSi_VAlarmHandler(void)
{
    void (*fn)(void *);
    int st;
    int vc;
    int now;
    int diff;
    int late;
    int k;
    OSVAlarm *a;

    OS_DisableIrqMask(4);
    *(volatile unsigned short *)0x04000004 &= ~0x20;
    *(unsigned int *)0x0380fff8 |= 4;

    st = *(volatile unsigned short *)0x04000004;
    OSi_UpdateVFrame((((st >> 8) & 0xff) | ((st << 1) & 0x100)) - 1);

    while ((a = OSi_VAlarmQueue.head) != 0) {
        vc = *(volatile unsigned short *)0x04000006;
        now = OSi_UpdateVFrame(vc);
        diff = now - a->frame;
        late = vc - a->fire;

        if (diff < 0 || (diff == 0 && late < 0)) {
            k = 0;
        } else {
            if (late < 0) {
                late += 263;
            }
            k = late <= a->delay ? 1 : 2;
        }

        switch (k) {
        case 0:
            OSi_SetVCountTimer(a);
            vc = *(volatile unsigned short *)0x04000006;
            if (a->fire != vc || a->frame != now) {
                return;
            }
            OS_DisableIrqMask(4);
            *(volatile unsigned short *)0x04000004 &= ~0x20;
            FUN_022c48e0(4);
            /* fall through */
        case 1:
            fn = a->handler;
            OSi_DetachVAlarm(a);
            a->handler = 0;
            if (fn != 0) {
                fn(a->arg);
            }
            if (a->period != 0 && a->canceled == 0) {
                a->handler = fn;
                a->frame = OSi_VFrameCount + 1;
                OSi_InsertVAlarm(a);
            }
            break;
        case 2:
            OSi_DetachVAlarm(a);
            a->frame = OSi_VFrameCount + 1;
            OSi_InsertVAlarm(a);
            break;
        }
    }
}

// Records the current V-count; if it went backwards a new frame has started
// and the frame count is bumped. Runs with IRQs masked and returns the
// (possibly bumped) frame count.
int OSi_UpdateVFrame(int v)
{
    int state = OS_DisableInterrupts();
    if (v < OSi_PreviousVCount) {
        OSi_VFrameCount = OSi_VFrameCount + 1;
    }
    OSi_PreviousVCount = v;
    OS_RestoreInterrupts(state);
    return OSi_VFrameCount;
}
