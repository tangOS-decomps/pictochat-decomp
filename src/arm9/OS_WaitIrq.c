// decomp: module=unk_autoload_0 addr=0x023305e8 name=OS_WaitIrq
#include "include/os_irq.h"

void FUN_02330f38(OSThreadQueue *queue);    // OS_SleepThread

#pragma thumb off

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

// Sleeps until one of irqFlags has fired, optionally forgetting earlier ones.
void OS_WaitIrq(int clear, OSIrqMask irqFlags)
{
    u32 enabled = OS_DisableInterrupts();
    if (clear) {
        OS_IRQ_CHECK_FLAG &= ~irqFlags;
    }
    (void)OS_RestoreInterrupts(enabled);

    while (!(irqFlags & OS_IRQ_CHECK_FLAG)) {
        FUN_02330f38(&OSi_IrqThreadQueue);
    }
}

#pragma thumb on
