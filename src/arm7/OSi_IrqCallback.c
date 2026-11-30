// decomp: module=arm7 addr=0x022c45b8 name=OSi_IrqCallback
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

// Runs the one-shot callback of OSi_IrqCallbackInfo slot `index` (a DMA or
// timer interrupt), flags the interrupt in the IRQ check word, and masks the
// interrupt again unless the slot asked to stay enabled.

void OSi_IrqCallback(int index)
{
    OSIrqMask imask = 1UL << OSi_IrqCallbackInfoIndex[index];
    void (*callback)(void *) = OSi_IrqCallbackInfo[index].func;
    u32 enable = OSi_IrqCallbackInfo[index].enable;

    OSi_IrqCallbackInfo[index].func = NULL;
    if (callback)
        callback(OSi_IrqCallbackInfo[index].arg);

    OS_IRQ_CHECK_FLAG |= imask;
    if (!enable)
        OS_DisableIrqMask(imask);
}
