// decomp: module=arm7 addr=0x022c53a4 name=OS_SetThreadPriority
// flags: -O4,s -noThumb

// Moves a thread to its new place in the priority-sorted thread list and reschedules.
// Fails for the idle thread and for threads not on the list.

#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OSi_InsertThreadToList(OSThread *thread);
extern void OSi_RescheduleThread(void);

int OS_SetThreadPriority(OSThread *thread, unsigned int prio)
{
    OSThread *t = G_03804f68.threadInfo.list;
    OSThread *prev = 0;
    int e = OS_DisableInterrupts();

    while (t != 0 && t != thread) {
        prev = t;
        t = t->next;
    }
    if (t == 0 || t == &G_03804f68.idleThread) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    if (t->priority != prio) {
        if (prev == 0)
            G_03804f68.threadInfo.list = thread->next;
        else
            prev->next = thread->next;
        thread->priority = prio;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(e);
    return 1;
}
