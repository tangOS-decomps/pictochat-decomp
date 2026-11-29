// decomp: module=unk_autoload_0 addr=0x02330fb4 name=OS_WakeupThreadDirect
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_WakeupThreadDirect(OSThread *thread)
{
    u32 enabled = OS_DisableInterrupts();
    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    (void)OS_RestoreInterrupts(enabled);
}
