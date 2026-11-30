// decomp: module=arm7 addr=0x022c4c84 name=OSi_InsertLinkToQueue
// flags: -O4,s -noThumb
#include "include/nitro/os/thread.h"

// Priority-ordered insert into a thread queue: walks from the head while the
// listed thread's priority is not greater than the new one's, bailing out if
// the thread is already linked, then splices before the stopping point (or
// onto the tail when the walk ran off the end).

void OSi_InsertLinkToQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *p;
    OSThread *link;

    p = queue->head;
    while (p != NULL && p->priority <= thread->priority) {
        if (p == thread) {
            return;
        }
        p = p->link.next;
    }

    if (p == NULL) {
        link = queue->tail;
        if (link == NULL) {
            queue->head = thread;
        } else {
            link->link.next = thread;
        }
        thread->link.prev = link;
        thread->link.next = NULL;
        queue->tail = thread;
    } else {
        link = p->link.prev;
        if (link == NULL) {
            queue->head = thread;
        } else {
            link->link.next = thread;
        }
        thread->link.prev = link;
        thread->link.next = p;
        p->link.prev = thread;
    }
}
