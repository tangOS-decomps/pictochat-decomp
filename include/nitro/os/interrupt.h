#ifndef NITRO_OS_INTERRUPT_H
#define NITRO_OS_INTERRUPT_H

// NitroSDK os/interrupt: prototypes as the matched definitions in src/ declare them.
// Every caller includes this header; do not re-declare these in a .c file.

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

#ifdef __cplusplus
}
#endif

#endif // NITRO_OS_INTERRUPT_H
