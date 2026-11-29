// decomp: module=arm7 addr=0x022c51c4 name=OSi_ExitThread
// flags: -O4,s -noThumb

// Runs the current thread's destructor once, then tears the thread down.

#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OSi_ExitThread_Destroy(void);

void OSi_ExitThread(void *arg)
{
    OSThread *thread = *G_03804f68.currentThreadPtr;
    void (*destructor)(void *) = thread->destructor;
    if (destructor != 0) {
        thread->destructor = 0;
        destructor(arg);
        (void)OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}
