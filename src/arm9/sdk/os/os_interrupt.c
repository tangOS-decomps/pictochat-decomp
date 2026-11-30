// flags: -O4,p
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"
#include "include/os_arena.h"

void OS_InitIrqTable(void)
{
    OSi_IrqThreadQueue.head = OSi_IrqThreadQueue.tail = NULL;
}

void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function)
{
    int i;
    OSIrqCallbackInfo *info;

    for (i = 0; i < OS_IRQ_TABLE_MAX; i++) {
        if (intrBit & 1) {
            info = NULL;

            // DMA and timer interrupts go through the SDK's own handlers,
            // which call the function stored here.
            if (8 <= i && i <= 11)
                info = &OSi_IrqCallbackInfo[i - 8];
            else if (3 <= i && i <= 6)
                info = &OSi_IrqCallbackInfo[i - 3 + 4];
            else
                OS_IRQTable[i] = function;

            if (info != NULL) {
                info->func = (void (*)(void *))function;
                info->arg = NULL;
                info->enable = TRUE;
            }
        }
        intrBit >>= 1;
    }
}

void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg)
{
    OSi_TimerCallbackInfo[timerNo].func = callback;
    OSi_TimerCallbackInfo[timerNo].arg = arg;
    (void)OS_EnableIrqMask((OSIrqMask)(1 << (OS_IE_TIMER0_SHIFT + timerNo)));
    OSi_TimerCallbackInfo[timerNo].enable = TRUE;
}

OSIrqMask OS_SetIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_EnableIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = prep | intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_DisableIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = prep & ~intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr)
{
    u16 ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IF;
    reg_OS_IF = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

// Linker-defined size of the IRQ stack (os_arena.h); it goes by its linked value.
#define SDK_IRQ_STACKSIZE G_00001000

#define HW_DTCM_IRQ_STACK_END_OFFSET 0x3f80
#define OSi_IRQ_STACK_TOP_MAGIC 0xfddb597d
#define OSi_IRQ_STACK_BOTTOM_MAGIC 0x7bf9dd5b

// Plants the guard words the IRQ stack check looks for.
void OS_SetIrqStackChecker(void)
{
    *(u32 *)(HW_DTCM + (HW_DTCM_IRQ_STACK_END_OFFSET - sizeof(u32))) = OSi_IRQ_STACK_TOP_MAGIC;
    *(u32 *)(HW_DTCM + HW_DTCM_IRQ_STACK_END_OFFSET - (s32)SDK_IRQ_STACKSIZE) = OSi_IRQ_STACK_BOTTOM_MAGIC;
}
