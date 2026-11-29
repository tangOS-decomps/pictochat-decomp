// decomp: module=arm7 addr=0x022c58e8 name=OS_UnlockMutex
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/thread.h"

extern OSThreadInfo G_03804f84;

void OS_UnlockMutex(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    if (mutex->thread == current) {
        if (--mutex->count == 0) {
            OSi_DequeueItem(current, mutex);
            mutex->thread = 0;
            OS_WakeupThread(&mutex->queue);
        }
    }
    OS_RestoreInterrupts(enabled);
}
