// decomp: module=arm7 addr=0x022c5204 name=OSi_ExitThread_Destroy
// flags: -O4,s -noThumb

// Unlinks the current thread from every list and wait queue, marks it terminated,
// wakes its joiners and switches away for good.

#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern unsigned int OS_DisableScheduler(void);
extern unsigned int OS_EnableScheduler(void);
extern void OSi_UnlockAllMutex(OSThread *thread);
extern void *OSi_RemoveSpecifiedLinkFromQueue(OSThreadQueue *queue, OSThread *thread);
extern void OSi_RemoveThreadFromList(OSThread *thread);
extern void OS_WakeupThread(OSThreadQueue *queue);
extern void OSi_RescheduleThread(void);
extern void OS_Terminate(void);

void OSi_ExitThread_Destroy(void)
{
    OSThread *thread = *G_03804f68.currentThreadPtr;
    int e;

    (void)OS_DisableScheduler();
    OSi_UnlockAllMutex(thread);
    if (thread->queue != 0)
        (void)OSi_RemoveSpecifiedLinkFromQueue(thread->queue, thread);
    OSi_RemoveThreadFromList(thread);
    thread->state = 2;
    OS_WakeupThread(&thread->joinQueue);
    (void)OS_EnableScheduler();
    e = OS_DisableInterrupts();
    OSi_RescheduleThread();
    OS_RestoreInterrupts(e);
    OS_Terminate();
}
