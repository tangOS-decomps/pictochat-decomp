// decomp: module=unk_autoload_0 addr=0x023305e8 name=OS_WaitIrq
#include "include/os_thread.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/thread.h"

#pragma thumb off

// Sleeps until one of irqFlags has fired, optionally forgetting earlier ones.
void OS_WaitIrq(int clear, OSIrqMask irqFlags)
{
    u32 enabled = OS_DisableInterrupts();
    if (clear) {
        OS_IRQ_CHECK_FLAG &= ~irqFlags;
    }
    (void)OS_RestoreInterrupts(enabled);

    while (!(irqFlags & OS_IRQ_CHECK_FLAG)) {
        OS_SleepThread(&OSi_IrqThreadQueue);
    }
}

#pragma thumb on
