// flags: -O4,s -noThumb

// Ends the calling thread with interrupts left disabled.

#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_ExitThread(void)
{
    (void)OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(G_03804f68.threadInfo.current, 0);
}
