// decomp: module=unk_autoload_0 addr=0x02330b68 name=OSi_RemoveLinkFromQueue
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Pops the first thread off the queue; NULL if the queue is empty.
OSThread *OSi_RemoveLinkFromQueue(OSThreadQueue *queue)
{
    OSThread *t = queue->head;

    if (t != NULL) {
        OSThread *next = t->link.next;
        queue->head = next;
        if (next != NULL) {
            next->link.prev = NULL;
        } else {
            queue->tail = NULL;
            t->queue = NULL;
        }
    }
    return t;
}
