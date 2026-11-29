// decomp: module=unk_autoload_0 addr=0x02330be8 name=OSi_InsertThreadToList
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

// Links the thread into the all-threads list, after every thread of
// equal or higher priority.
void OSi_InsertThreadToList(OSThread *thread)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;

    while (t != NULL && t->priority < thread->priority) {
        pre = t;
        t = t->next;
    }

    if (pre == NULL) {
        thread->next = OSi_ThreadInfo.list;
        OSi_ThreadInfo.list = thread;
    } else {
        thread->next = pre->next;
        pre->next = thread;
    }
}
