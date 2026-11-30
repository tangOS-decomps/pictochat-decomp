// flags: -O4,p -noThumb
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
