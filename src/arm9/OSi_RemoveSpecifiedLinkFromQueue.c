// decomp: module=unk_autoload_0 addr=0x02330b8c name=OSi_RemoveSpecifiedLinkFromQueue
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Takes the given thread out of the queue; returns it, or NULL if it was
// not queued there.
OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *t = queue->head;
    OSThread *next;
    OSThread *prev;

    while (t != NULL) {
        next = t->link.next;
        if (t == thread) {
            prev = t->link.prev;

            if (queue->head == t)
                queue->head = next;
            else
                prev->link.next = next;

            if (queue->tail == t)
                queue->tail = prev;
            else
                next->link.prev = prev;
            break;
        }
        t = next;
    }
    return t;
}
