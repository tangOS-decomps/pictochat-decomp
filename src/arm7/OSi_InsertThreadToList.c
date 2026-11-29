// decomp: module=arm7 addr=0x022c4d84 name=OSi_InsertThreadToList
// flags: -O4,s -noThumb
#include "include/nitro/os/thread.h"

// Inserts `thread` into the all-threads list (OSi_ThreadInfo.list), keeping
// it sorted by priority in ascending order (the new thread lands after every
// strictly smaller value).

void OSi_InsertThreadToList(OSThread *thread)
{
    OSThread *cur;
    OSThread *prev = NULL;
    OSThread *head = OSi_ThreadInfo.list;

    for (cur = head; cur != NULL && cur->priority < thread->priority; cur = cur->next) {
        prev = cur;
    }

    if (prev == NULL) {
        thread->next = head;
        OSi_ThreadInfo.list = thread;
    } else {
        thread->next = prev->next;
        prev->next = thread;
    }
}
