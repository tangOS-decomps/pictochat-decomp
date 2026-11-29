// decomp: module=arm7 addr=0x022c59a4 name=OSi_DequeueItem
// flags: -O4,s -noThumb
#include "include/nitro/os/thread.h"

/* Unlinks a mutex from the list of mutexes its owner thread holds. */
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next = mutex->link.next;
    OSMutex *prev = mutex->link.prev;

    if (next == 0) {
        thread->mutexQueue.tail = prev;
    } else {
        next->link.prev = prev;
    }
    if (prev == 0) {
        thread->mutexQueue.head = next;
    } else {
        prev->link.next = next;
    }
}
