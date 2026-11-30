// decomp: module=unk_autoload_0 addr=0x02330ecc name=OSi_ExitThread
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OSi_ExitThread(void *arg)
{
    OSThread *currentThread = *OSi_CurrentThreadPtr;
    void (*destructor)(void *) = currentThread->destructor;

    if (destructor) {
        currentThread->destructor = NULL;
        destructor(arg);
        (void)OS_DisableInterrupts();
    }
    OSi_ExitThread_Destroy();
}
