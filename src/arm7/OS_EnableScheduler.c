// decomp: module=arm7 addr=0x022c5584 name=OS_EnableScheduler
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Lowers the scheduler-disable count (G_03804f68[1]) if it is nonzero and
// returns the old count (0 when it was already zero).

extern unsigned int G_03804f68[];

unsigned int OS_EnableScheduler(void)
{
    unsigned int old;
    int e = OS_DisableInterrupts();
    old = 0;
    if (G_03804f68[1] != 0) {
        old = G_03804f68[1];
        G_03804f68[1] = old - 1;
    }
    OS_RestoreInterrupts(e);
    return old;
}
