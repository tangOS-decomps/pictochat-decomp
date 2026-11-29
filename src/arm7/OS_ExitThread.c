// decomp: module=arm7 addr=0x022c5140 name=OS_ExitThread
// flags: -O4,s -noThumb

// Ends the calling thread with interrupts left disabled.

#include "include/os_thread_arm7.h"

extern int OS_DisableInterrupts(void);
extern void OSi_ExitThread_ArgSpecified(OSThread *thread, void *arg);

void OS_ExitThread(void)
{
    (void)OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(G_03804f68.threadInfo.current, 0);
}
