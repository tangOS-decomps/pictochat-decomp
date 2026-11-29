#ifndef OS_IRQ_H
#define OS_IRQ_H

// NitroSDK os_irq.c / os_interrupt.c: interrupt masks, the IRQ handler table
// and the callbacks the SDK keeps for DMA and timer interrupts.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef NULL
#define NULL 0
#endif

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

typedef u32 OSIrqMask;
typedef void (*OSIrqFunction)(void);

#define reg_OS_IME (*(volatile u16 *)0x04000208)
#define reg_OS_IE  (*(volatile u32 *)0x04000210)
#define reg_OS_IF  (*(volatile u32 *)0x04000214)

#define OS_IRQ_TABLE_MAX 22
#define OS_IE_DMA0       (1 << 8)
#define OS_IE_TIMER0     (1 << 3)

// DTCM: the handler table at the start, the BIOS IRQ check flags near the top.
// The DTCM base is a linker symbol (SDK_AUTOLOAD_DTCM_START) with no row in
// symbols.txt, so it goes by its linked address.
extern OSIrqFunction G_03000000[];
#define OS_IRQTable G_03000000
#define HW_DTCM ((u32)G_03000000)
// The IRQ handler ORs each serviced interrupt's bit into this word.
#define OS_IRQ_CHECK_FLAG (*(volatile OSIrqMask *)(HW_DTCM + 0x3ff8))

typedef struct OSThreadQueue {
    struct OSThread *head;
    struct OSThread *tail;
} OSThreadQueue;

// Threads sleeping in OS_WaitIrq until an IRQ wakes them (DTCM).
extern OSThreadQueue G_03000060;
#define OSi_IrqThreadQueue G_03000060

typedef struct OSIrqCallbackInfo {
    void (*func)(void *arg);    // 0x00
    u32 enable;                 // 0x04
    void *arg;                  // 0x08
} OSIrqCallbackInfo;

// Four DMA channels, then four timers.
extern OSIrqCallbackInfo G_023c075c[8];
#define OSi_IrqCallbackInfo G_023c075c

static inline u16 OS_DisableIrq(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 0;
    return prep;
}

static inline u16 OS_RestoreIrq(u16 enable)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = enable;
    return prep;
}

OSIrqMask OS_SetIrqMask(OSIrqMask intr);
OSIrqMask OS_EnableIrqMask(OSIrqMask intr);
OSIrqMask OS_DisableIrqMask(OSIrqMask intr);
OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
void OS_SetIrqStackChecker(void);
void OS_InitIrqTable(void);
void OS_WaitIrq(int clear, OSIrqMask irqFlags);
void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function);
void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg);

#ifdef __cplusplus
}
#endif

#endif // OS_IRQ_H
