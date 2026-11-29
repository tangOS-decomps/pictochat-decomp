// decomp: module=arm7 addr=0x022c5350 name=OS_WakeupThreadDirect
// flags: -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

void OS_WakeupThreadDirect(char *object)
{
    int state = OS_DisableInterrupts();
    *(int *)(object + 0x48) = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(state);
}
