// decomp: module=arm7 addr=0x022c5980 name=OSi_EnqueueTail
// flags: -noThumb
#include "include/nitro/os/mutex.h"

// Appends `mutex` to the list of mutexes `thread` holds.
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex)
{
    OSMutex *tail = thread->mutexQueue.tail;

    if (tail == NULL) {
        thread->mutexQueue.head = mutex;
    } else {
        tail->link.next = mutex;
    }
    mutex->link.prev = tail;
    mutex->link.next = NULL;
    thread->mutexQueue.tail = mutex;
}
