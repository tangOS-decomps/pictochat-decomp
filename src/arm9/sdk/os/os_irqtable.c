// flags: -O4,p
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

// Default IRQ table entry.
void OS_IrqDummy(void)
{
}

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

void OSi_IrqDma0(void)
{
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void)
{
    OSi_IrqCallback(1);
}

void OSi_IrqDma2(void)
{
    OSi_IrqCallback(2);
}

void OSi_IrqDma3(void)
{
    OSi_IrqCallback(3);
}

void OSi_IrqTimer0(void)
{
    OSi_IrqCallback(4);
}

void OSi_IrqTimer1(void)
{
    OSi_IrqCallback(5);
}

void OSi_IrqTimer2(void)
{
    OSi_IrqCallback(6);
}

void OSi_IrqTimer3(void)
{
    OSi_IrqCallback(7);
}
