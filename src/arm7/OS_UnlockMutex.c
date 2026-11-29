// decomp: module=arm7 addr=0x022c58e8 name=OS_UnlockMutex
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

extern OSThreadInfo G_03804f84;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OSi_DequeueItem(OSThread *thread, OSMutex *mutex);
extern void OS_WakeupThread(OSThreadQueue *queue);

void OS_UnlockMutex(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    if (mutex->thread == current) {
        if (--mutex->count == 0) {
            OSi_DequeueItem(current, mutex);
            mutex->thread = 0;
            OS_WakeupThread(&mutex->queue);
        }
    }
    OS_RestoreInterrupts(enabled);
}
