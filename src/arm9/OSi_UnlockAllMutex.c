// decomp: module=unk_autoload_0 addr=0x02331400 name=OSi_UnlockAllMutex
#include "include/os_thread.h"

// Releases every mutex the thread still holds (it is exiting).
void OSi_UnlockAllMutex(OSThread *thread)
{
    OSMutex *mutex;

    while (thread->mutexQueue.head) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = NULL;
        OS_WakeupThread(&mutex->queue);
    }
}
