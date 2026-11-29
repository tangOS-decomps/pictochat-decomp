// decomp: module=unk_autoload_0 addr=0x02330c20 name=OSi_RemoveThreadFromList
#include "include/os_thread.h"
#include "include/nitro/os/thread.h"

void OSi_RemoveThreadFromList(OSThread *thread)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;

    while (t != NULL && t != thread) {
        pre = t;
        t = t->next;
    }

    if (pre == NULL)
        OSi_ThreadInfo.list = thread->next;
    else
        pre->next = thread->next;
}
