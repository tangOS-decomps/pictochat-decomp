// decomp: module=unk_autoload_0 addr=0x023313c8 name=OS_UnlockMutex
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/thread.h"

void OS_UnlockMutex(OSMutex *mutex)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = OS_GetCurrentThread();

    if (mutex->thread == currentThread && --mutex->count == 0) {
        OSi_DequeueItem(currentThread, mutex);
        mutex->thread = NULL;
        OS_WakeupThread(&mutex->queue);
    }

    (void)OS_RestoreInterrupts(enabled);
}
