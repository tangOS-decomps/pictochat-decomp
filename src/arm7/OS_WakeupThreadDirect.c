// decomp: module=arm7 addr=0x022c5350 name=OS_WakeupThreadDirect
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_WakeupThreadDirect(OSThread *thread)
{
    int state = OS_DisableInterrupts();
    thread->state = OS_THREAD_STATE_READY;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}
