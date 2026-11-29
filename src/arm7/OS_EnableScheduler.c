// decomp: module=arm7 addr=0x022c5584 name=OS_EnableScheduler
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Lowers the scheduler-disable count (OSi_RescheduleCount) if it is nonzero
// and returns the old count (0 when it was already zero).

u32 OS_EnableScheduler(void)
{
    u32 old;
    u32 e = OS_DisableInterrupts();
    old = 0;
    if (OSi_RescheduleCount != 0) {
        old = OSi_RescheduleCount;
        OSi_RescheduleCount = old - 1;
    }
    OS_RestoreInterrupts(e);
    return old;
}
