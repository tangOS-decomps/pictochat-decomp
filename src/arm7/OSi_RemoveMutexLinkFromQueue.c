// decomp: module=arm7 addr=0x022c4d54 name=OSi_RemoveMutexLinkFromQueue
// flags: -O4,s -noThumb

// Pops the first mutex off a thread's held-mutex list.

#include "include/nitro/os/mutex.h"

OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *mutex = queue->head;
    OSMutex *next;
    if (mutex != 0) {
        next = mutex->link.next;
        queue->head = next;
        if (next != 0)
            next->link.prev = 0;
        else
            queue->tail = 0;
    }
    return mutex;
}
