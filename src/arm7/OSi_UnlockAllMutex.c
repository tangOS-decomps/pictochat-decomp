// decomp: module=arm7 addr=0x022c5948 name=OSi_UnlockAllMutex
// flags: -O4,s -noThumb

// Releases every mutex the thread still holds and wakes their waiters.

#include "include/os_thread_arm7.h"
#include "include/nitro/os/mutex.h"
#include "include/nitro/os/thread.h"

void OSi_UnlockAllMutex(OSThread *thread)
{
    OSMutex *mutex;
    while (thread->mutexQueueHead != 0) {
        mutex = OSi_RemoveMutexLinkFromQueue(&thread->mutexQueueHead);
        mutex->count = 0;
        mutex->thread = 0;
        OS_WakeupThread(&mutex->queue);
    }
}
