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

#ifdef SDK_ARM7
#define OS_IRQ_TABLE_MAX 25
#else
#define OS_IRQ_TABLE_MAX 22
#endif
// Interrupt enable / request bits (REG_IE, REG_IF).
#define OS_IE_V_BLANK    (1 << 0)
#define OS_IE_H_BLANK    (1 << 1)
#define OS_IE_V_COUNT    (1 << 2)
#define OS_IE_TIMER0     (1 << 3)
#define OS_IE_TIMER1     (1 << 4)
#define OS_IE_TIMER2     (1 << 5)
#define OS_IE_TIMER3     (1 << 6)
#define OS_IE_DMA0       (1 << 8)
#define OS_IE_DMA1       (1 << 9)
#define OS_IE_DMA2       (1 << 10)
#define OS_IE_DMA3       (1 << 11)
#define OS_IE_FIFO_RECV  (1 << 18)
#define OS_IE_CARD_IREQ  (1 << 20)
#define OS_IE_MASK_ALL   0x003fffff

typedef struct OSThreadQueue {
    struct OSThread *head;
    struct OSThread *tail;
} OSThreadQueue;

typedef struct OSIrqCallbackInfo {
    void (*func)(void *arg);    // 0x00
    u32 enable;                 // 0x04: leave the interrupt enabled after the callback
    void *arg;                  // 0x08
} OSIrqCallbackInfo;

// OSi_IrqCallbackInfo slots: four DMA channels, then four timers (then, on
// the ARM7, the V-blank).
#define OSi_IRQCALLBACK_NO_DMA0 0
#define OSi_IRQCALLBACK_NO_TIMER0 4
#define OSi_IRQCALLBACK_NO_VBLANK 8

#define OS_IE_TIMER0_SHIFT 3

#ifdef SDK_ARM7

// ARM7 private WRAM.
extern OSIrqFunction G_038048e0[];
#define OS_IRQTable G_038048e0
// The IRQ handler ORs each serviced interrupt's bit into this word.
#define OS_IRQ_CHECK_FLAG (*(volatile OSIrqMask *)0x0380fff8)

// Threads sleeping in OS_WaitIrq until an IRQ wakes them.
extern OSThreadQueue G_03804eec;
#define OSi_IrqThreadQueue G_03804eec

extern OSIrqCallbackInfo G_03804ef4[9];
#define OSi_IrqCallbackInfo G_03804ef4
// Which IE bit each OSi_IrqCallbackInfo slot belongs to.
extern const u16 G_038048cc[9];
#define OSi_IrqCallbackInfoIndex G_038048cc

#else

// DTCM: the handler table at the start, the BIOS IRQ check flags near the top.
// The DTCM base is a linker symbol (SDK_AUTOLOAD_DTCM_START) with no row in
// symbols.txt, so it goes by its linked address.
extern OSIrqFunction G_03000000[];
#define OS_IRQTable G_03000000
#define HW_DTCM ((u32)G_03000000)
// The IRQ handler ORs each serviced interrupt's bit into this word.
#define OS_IRQ_CHECK_FLAG (*(volatile OSIrqMask *)(HW_DTCM + 0x3ff8))

// Threads sleeping in OS_WaitIrq until an IRQ wakes them (DTCM).
extern OSThreadQueue G_03000060;
#define OSi_IrqThreadQueue G_03000060

extern OSIrqCallbackInfo G_023c075c[8];
#define OSi_IrqCallbackInfo G_023c075c

#endif // SDK_ARM7

// V-blanks counted since boot, in the shared system area.
#define HW_VBLANK_COUNT (*(vu32 *)0x02fffc3c)

// The timer entries follow the four DMA entries.
#define OSi_TimerCallbackInfo (&OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_TIMER0])

static inline u16 OS_DisableIrq(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 0;
    return prep;
}

static inline u16 OS_EnableIrq(void)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = 1;
    return prep;
}

static inline u16 OS_RestoreIrq(u16 enable)
{
    u16 prep = reg_OS_IME;
    reg_OS_IME = enable;
    return prep;
}

static inline u32 OS_GetVBlankCount(void)
{
    return HW_VBLANK_COUNT;
}

OSIrqMask OS_ResetRequestIrqMask(OSIrqMask intr);
void OS_WaitIrq(int clear, OSIrqMask irqFlags);

#ifdef __cplusplus
}
#endif

#endif // OS_IRQ_H
