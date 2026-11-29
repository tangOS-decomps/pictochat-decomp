// decomp: module=unk_autoload_0 addr=0x02330ffc name=OS_SetThreadPriority
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

int OS_SetThreadPriority(OSThread *thread, u32 prio)
{
    OSThread *t = OSi_ThreadInfo.list;
    OSThread *pre = NULL;
    u32 enabled = OS_DisableInterrupts();

    while (t != NULL && t != thread) {
        pre = t;
        t = t->next;
    }

    // Unknown threads and the idle thread keep their priority.
    if (t == NULL || t == &OSi_IdleThread) {
        (void)OS_RestoreInterrupts(enabled);
        return 0;
    }

    if (t->priority != prio) {
        if (pre == NULL)
            OSi_ThreadInfo.list = thread->next;
        else
            pre->next = thread->next;

        thread->priority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }

    (void)OS_RestoreInterrupts(enabled);
    return 1;
}
