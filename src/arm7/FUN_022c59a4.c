// decomp: module=arm7 addr=0x022c59a4 name=FUN_022c59a4
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

/* Unlinks a mutex from the list of mutexes its owner thread holds. */
void FUN_022c59a4(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next = mutex->linkNext;
    OSMutex *prev = mutex->linkPrev;

    if (next == 0) {
        thread->mutexQueueTail = prev;
    } else {
        next->linkPrev = prev;
    }
    if (prev == 0) {
        thread->mutexQueueHead = next;
    } else {
        prev->linkNext = next;
    }
}
