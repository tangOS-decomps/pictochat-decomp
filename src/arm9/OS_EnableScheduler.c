// decomp: module=unk_autoload_0 addr=0x023310b0 name=OS_EnableScheduler
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

u32 OS_EnableScheduler(void)
{
    u32 enabled = OS_DisableInterrupts();
    u32 count = 0;

    if (OSi_RescheduleCount > 0) {
        count = OSi_RescheduleCount--;
    }
    (void)OS_RestoreInterrupts(enabled);
    return count;
}
