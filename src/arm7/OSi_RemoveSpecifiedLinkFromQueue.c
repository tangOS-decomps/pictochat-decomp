// decomp: module=arm7 addr=0x022c4cfc name=OSi_RemoveSpecifiedLinkFromQueue
// flags: -O4,s -noThumb
#include "include/nitro/os/thread.h"

// Unlinks `thread` from a thread queue by walking the chain from the head.
// Returns the thread that was removed, or NULL when it was not on this queue.

OSThread *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread)
{
    OSThread *node = queue->head;

    while (node != NULL) {
        OSThread *next = node->link.next;
        if (node == thread) {
            OSThread *prev = node->link.prev;
            if (queue->head == node) {
                queue->head = next;
            } else {
                prev->link.next = next;
            }
            if (queue->tail == node) {
                queue->tail = prev;
            } else {
                next->link.prev = prev;
            }
            break;
        }
        node = next;
    }
    return node;
}
