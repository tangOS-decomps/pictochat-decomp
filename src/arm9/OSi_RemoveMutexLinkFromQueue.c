// decomp: module=unk_autoload_0 addr=0x02330bcc name=OSi_RemoveMutexLinkFromQueue
#include "include/os_thread.h"
#include "include/nitro/os/mutex.h"

// Pops the first mutex off a thread's held-mutex queue; NULL if empty.
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *mutex = queue->head;

    if (mutex != NULL) {
        OSMutex *next = mutex->link.next;
        queue->head = next;
        if (next != NULL)
            next->link.prev = NULL;
        else
            queue->tail = NULL;
    }
    return mutex;
}
