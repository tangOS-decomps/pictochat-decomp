// decomp: module=arm7 addr=0x022c6b38 name=OSi_VAlarmHandler
// flags: -O4,s -noThumb
// size: 0x1b0 - 0x1a0 of code plus the four trailing pool words (0x04000004,
// 0x0380fff8, 0x04000006 and 0x0380520c).
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/valarm.h"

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

extern void FUN_022c48e0(unsigned int mask);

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
