// decomp: module=arm7 addr=0x022c5864 name=OS_LockMutex
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

extern OSThreadInfo G_03804f84;

void OS_LockMutex(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    for (;;) {
        OSThread *owner = ((volatile OSMutex *)mutex)->thread;

        if (owner == 0) {
            mutex->thread = current;
            mutex->count++;
            OSi_EnqueueTail(current, mutex);
            break;
        } else if (owner == current) {
            mutex->count++;
            break;
        } else {
            current->mutex = mutex;
            OS_SleepThread(&mutex->queue);
            current->mutex = 0;
        }
    }
    OS_RestoreInterrupts(enabled);
}
