// decomp: module=unk_autoload_0 addr=0x0233144c name=OSi_DequeueItem
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Unlinks the mutex from the thread's held-mutex queue.
void OSi_DequeueItem(OSThread *thread, OSMutex *mutex)
{
    OSMutex *next = mutex->link.next;
    OSMutex *prev = mutex->link.prev;

    if (next == NULL)
        thread->mutexQueue.tail = prev;
    else
        next->link.prev = prev;

    if (prev == NULL)
        thread->mutexQueue.head = next;
    else
        prev->link.next = next;
}
