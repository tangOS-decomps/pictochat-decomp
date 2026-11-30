// decomp: module=arm7 addr=0x022c5948 name=OSi_UnlockAllMutex
// flags: -O4,s -noThumb

// Releases every mutex the thread still holds and wakes their waiters.

#include "include/nitro/os/mutex.h"
#include "include/nitro/os/thread.h"

void OSi_UnlockAllMutex(OSThread *thread)
{
    OSMutex *mutex;
    while (thread->mutexQueue.head != 0) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueue);
        mutex->count = 0;
        mutex->thread = 0;
        OS_WakeupThread(&mutex->queue);
    }
}
