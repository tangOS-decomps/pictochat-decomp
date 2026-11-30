// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/os_wram_arm7.h"
#include "include/os_irq.h"

void OS_IrqDummy(void)
{
}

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

// Interrupt entry for DMA channel 0: OSi_IrqCallback(0), called through its
// WRAM run address.

void OSi_IrqDma0(void)
{
    FUN_037fc048(0);
}

// Interrupt entry for DMA channel 1: OSi_IrqCallback(1), called through its
// WRAM run address.

void OSi_IrqDma1(void)
{
    FUN_037fc048(1);
}

// Interrupt entry for DMA channel 2: OSi_IrqCallback(2), called through its
// WRAM run address.

void OSi_IrqDma2(void)
{
    FUN_037fc048(2);
}

// Interrupt entry for DMA channel 3: OSi_IrqCallback(3), called through its
// WRAM run address.

void OSi_IrqDma3(void)
{
    FUN_037fc048(3);
}

// Interrupt entry for timer 0: OSi_IrqCallback(4), called through
// its WRAM run address.

void OSi_IrqTimer0(void)
{
    FUN_037fc048(4);
}

// Interrupt entry for timer 1: OSi_IrqCallback(5), called through
// its WRAM run address.

void OSi_IrqTimer1(void)
{
    FUN_037fc048(5);
}

// Interrupt entry for timer 2: OSi_IrqCallback(6), called through
// its WRAM run address.

void OSi_IrqTimer2(void)
{
    FUN_037fc048(6);
}

// Interrupt entry for timer 3: OSi_IrqCallback(7), called through
// its WRAM run address.

void OSi_IrqTimer3(void)
{
    FUN_037fc048(7);
}

// V-blank interrupt entry: bumps the V-blank counter at 0x02fffc3c, runs the
// V-blank callback slot of OSi_IrqCallbackInfo and sets the V-blank bit of the
// IRQ check flag. The SDK calls this slot's function with no argument, through
// the same cast.

void OSi_IrqVBlank(void)
{
    void (*func)(void);
    func = (void (*)(void))OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_VBLANK].func;
    HW_VBLANK_COUNT++;
    if (func != 0)
        func();
    OS_IRQ_CHECK_FLAG |= OS_IE_V_BLANK;
}
