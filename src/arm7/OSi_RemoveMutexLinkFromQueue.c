// decomp: module=arm7 addr=0x022c4d54 name=OSi_RemoveMutexLinkFromQueue
// flags: -O4,s -noThumb

// Pops the first mutex off a thread's held-mutex list.

#include "include/os_thread_arm7.h"
#include "include/nitro/os/mutex.h"
typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;
OSMutex *OSi_RemoveMutexLinkFromQueue(OSMutexQueue *queue)
{
    OSMutex *mutex = queue->head;
    OSMutex *next;
    if (mutex != 0) {
        next = mutex->linkNext;
        queue->head = next;
        if (next != 0)
            next->linkPrev = 0;
        else
            queue->tail = 0;
    }
    return mutex;
}
