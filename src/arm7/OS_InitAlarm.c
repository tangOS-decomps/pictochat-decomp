// decomp: module=arm7 addr=0x022c638c name=OS_InitAlarm
// flags: -O4,s -noThumb
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"

// One-shot bring-up of the block at 0x03805200: marks it started, runs
// OSi_SetTimerReserved, clears both counters and enables IRQ line 0x10.
//
// Two spellings are load-bearing here. The block has to be reached through a
// local pointer holding the raw address - an `extern` symbol, or the address
// used inline at each field, colours the base/value registers the other way
// round. And `-O4,s` is what makes the guard branch to the shared epilogue;
// under any `,p` level mwcc inlines a `popne`/`bxne` return instead.

typedef struct {
    unsigned short started; /* +0x00 */
    int a;                  /* +0x04 */
    int b;                  /* +0x08 */
} Block022c638c;

void OS_InitAlarm(void)
{
    Block022c638c *p = (Block022c638c *)0x03805200;

    if (p->started == 0) {
        p->started = 1;
        OSi_SetTimerReserved();
        p->a = 0;
        p->b = 0;
        OS_DisableIrqMask(0x10);
    }
}
