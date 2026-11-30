// decomp: module=unk_autoload_0 addr=0x0233142c name=OSi_EnqueueTail
#include "include/os_thread.h"
#include "include/nitro/os/system.h"
#include "include/nitro/os/mutex.h"

// Appends the mutex to the thread's held-mutex queue.
void OSi_EnqueueTail(OSThread *thread, OSMutex *mutex)
{
    OSMutex *prev = thread->mutexQueue.tail;

    if (prev == NULL)
        thread->mutexQueue.head = mutex;
    else
        prev->link.next = mutex;

    mutex->link.prev = prev;
    mutex->link.next = NULL;
    thread->mutexQueue.tail = mutex;
}
