// decomp: module=arm7 addr=0x022c554c name=OS_DisableScheduler
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Raises the scheduler-disable count (OSi_RescheduleCount) unless it is
// already at its maximum and returns the old count. On the saturated path the
// result is left unset, which is why the ROM's `mov r4, r3` is conditional.

u32 OS_DisableScheduler(void)
{
    u32 old;
    u32 e = OS_DisableInterrupts();
    if (OSi_RescheduleCount < 0xffffffff) {
        old = OSi_RescheduleCount;
        OSi_RescheduleCount = old + 1;
    }
    OS_RestoreInterrupts(e);
    return old;
}
