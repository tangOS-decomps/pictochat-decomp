#ifndef NITRO_OS_INTERRUPT_H
#define NITRO_OS_INTERRUPT_H

// NitroSDK os_interrupt / os_irqHandler: interrupt masking, the IRQ handler
// table and the IRQ entry point.

#include "include/nds/types.h"
#include "include/os_irq.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 OS_DisableInterrupts(void);
u32 OS_DisableInterrupts_IrqAndFiq(void);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
u32 OS_EnableInterrupts(void);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
u32 OS_GetCpsrIrq(void);
void OS_InitIrqTable(void);
void OS_IrqHandler(void);
void OS_IrqHandler_ThreadSwitch(void);
u32 OS_RestoreInterrupts(u32 state);
u32 OS_RestoreInterrupts_IrqAndFiq(u32 state);
void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function);
OSIrqMask OS_SetIrqMask(OSIrqMask intr);
void OS_SetIrqStackChecker(void);
void OS_WaitVBlankIntr(void);
void OSi_IrqCallback(int index);

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
void OS_WaitIrq(int clear, OSIrqMask irqFlags);

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_INTERRUPT_H
