// decomp: module=arm7 addr=0x022c5864 name=FUN_022c5864
// flags: -O4,s -noThumb
#include "include/os_thread_arm7.h"

extern OSThreadInfo G_03804f84;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern void OS_SleepThread(OSThreadQueue *queue);
extern void FUN_022c5980(OSThread *thread, OSMutex *mutex);

void FUN_022c5864(OSMutex *mutex)
{
    int enabled = OS_DisableInterrupts();
    OSThread *current = G_03804f84.current;

    for (;;) {
        OSThread *owner = ((volatile OSMutex *)mutex)->thread;

        if (owner == 0) {
            mutex->thread = current;
            mutex->count++;
            FUN_022c5980(current, mutex);
            break;
        } else if (owner == current) {
            mutex->count++;
            break;
        } else {
            current->mutex = mutex;
            OS_SleepThread(&mutex->queue);
            current->mutex = 0;
        }
    }
    OS_RestoreInterrupts(enabled);
}
