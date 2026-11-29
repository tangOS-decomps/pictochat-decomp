// decomp: module=unk_autoload_0 addr=0x02331374 name=OS_LockMutex
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/thread.h"

// Takes the mutex, sleeping while another thread holds it; the owner may
// take it again (the count nests).
void OS_LockMutex(OSMutex *mutex)
{
    u32 enabled = OS_DisableInterrupts();
    OSThread *currentThread = OS_GetCurrentThread();

    for (;;) {
        OSThread *ownerThread = mutex->thread;

        if (ownerThread == NULL) {
            mutex->thread = currentThread;
            mutex->count++;
            OSi_EnqueueTail(currentThread, mutex);
            break;
        } else if (ownerThread == currentThread) {
            mutex->count++;
            break;
        } else {
            currentThread->mutex = mutex;
            OS_SleepThread(&mutex->queue);
            currentThread->mutex = NULL;
        }
    }

    (void)OS_RestoreInterrupts(enabled);
}
