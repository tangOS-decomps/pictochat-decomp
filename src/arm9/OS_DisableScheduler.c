// decomp: module=unk_autoload_0 addr=0x0233108c name=OS_DisableScheduler
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

// Holds off thread switches; nests. Returns the previous hold count.
u32 OS_DisableScheduler(void)
{
    u32 enabled = OS_DisableInterrupts();
    u32 count;

    if (OSi_RescheduleCount < (u32)(0 - 1)) {
        count = OSi_RescheduleCount++;
    }
    (void)OS_RestoreInterrupts(enabled);
    return count;
}
