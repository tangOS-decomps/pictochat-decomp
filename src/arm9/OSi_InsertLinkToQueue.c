// decomp: module=unk_autoload_0 addr=0x02330b0c name=OSi_InsertLinkToQueue
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Puts the thread into the queue behind every thread of equal or higher
// priority (lower number); does nothing if it is already there.
void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *next = queue->head;

    while (next != NULL && next->priority <= thread->priority) {
        if (next == thread)
            return;
        next = next->link.next;
    }

    if (next == NULL) {
        OSThread *prev = queue->tail;
        if (prev == NULL)
            queue->head = thread;
        else
            prev->link.next = thread;
        thread->link.prev = prev;
        thread->link.next = NULL;
        queue->tail = thread;
    } else {
        OSThread *prev = next->link.prev;
        if (prev == NULL)
            queue->head = thread;
        else
            prev->link.next = thread;
        thread->link.prev = prev;
        thread->link.next = next;
        next->link.prev = thread;
    }
}
