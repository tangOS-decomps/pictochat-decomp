// decomp: module=unk_autoload_0 addr=0x02330660 name=OSi_IrqCallback
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

extern u16 G_02369df0[8];                   // IRQ bit of each callback slot
#define OSi_IrqCallbackInfoIndex G_02369df0

// Shared body of the DMA and timer IRQ handlers: run the one-shot callback,
// flag the IRQ for OS_WaitIrq, and mask it again unless it was enabled.
void OSi_IrqCallback(int index)
{
    OSIrqMask imask = 1 << OSi_IrqCallbackInfoIndex[index];
    void (*callback)(void *) = OSi_IrqCallbackInfo[index].func;
    u32 enable = OSi_IrqCallbackInfo[index].enable;

    OSi_IrqCallbackInfo[index].func = NULL;
    if (callback != NULL)
        callback(OSi_IrqCallbackInfo[index].arg);

    OS_IRQ_CHECK_FLAG |= imask;
    if (!enable)
        OS_DisableIrqMask(imask);
}
