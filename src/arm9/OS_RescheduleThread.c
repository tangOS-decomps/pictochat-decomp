// decomp: module=unk_autoload_0 addr=0x02330fe8 name=OS_RescheduleThread
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_RescheduleThread(void)
{
    u32 enabled = OS_DisableInterrupts();
    OSi_RescheduleThread();
    (void)OS_RestoreInterrupts(enabled);
}
