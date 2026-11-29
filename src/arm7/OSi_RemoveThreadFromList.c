// decomp: module=arm7 addr=0x022c4de4 name=OSi_RemoveThreadFromList
// flags: -O4,s -noThumb

// Unlinks a thread from the global thread list (OSi_ThreadInfo.list).

#include "include/os_thread_arm7.h"
#include "include/nitro/os/thread.h"
void OSi_RemoveThreadFromList(OSThread *thread)
{
    OSThread *t = G_03804f68.threadInfo.list;
    OSThread *prev = 0;
    while (t != 0 && t != thread) {
        prev = t;
        t = t->next;
    }
    if (prev == 0)
        G_03804f68.threadInfo.list = thread->next;
    else
        prev->next = thread->next;
}
