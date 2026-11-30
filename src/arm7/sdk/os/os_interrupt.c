// flags: -O4,p -noThumb
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/tick.h"
#include "include/os_wram_arm7.h"

// size: 0x24 - includes the two trailing pool words; Ghidra's cached 0x1c
// stops at `bx lr` (see notes/pictochat-layout.md).

// Empties the queue of threads waiting in OS_WaitIrq and resets the V-blank
// counter in the shared system area.

void OS_InitIrqTable(void)
{
    OSi_IrqThreadQueue.tail = NULL;
    OSi_IrqThreadQueue.head = NULL;
    HW_VBLANK_COUNT = 0;
}

// Installs `function` for every interrupt named by `intrBit`, walking the IE
// bits in order. DMA (bits 8..0xb), timer (bits 3..6) and V-blank (bit 0)
// interrupts go through their OSi_IrqCallbackInfo slot; every other bit gets
// its OS_IRQTable entry.
//
// A slot is written as a whole (func / enable / arg), which is what fuses into
// the single `stm`; the V-blank slot address folds to a plain pool word.

void OS_SetIrqFunction(OSIrqMask intrBit, OSIrqFunction function)
{
    int i;

    for (i = 0; i < OS_IRQ_TABLE_MAX; i++) {
        if (intrBit & 1) {
            OSIrqCallbackInfo *info = NULL;

            if (i >= 8 && i <= 0xb) {
                info = &OSi_IrqCallbackInfo[i - 8 + OSi_IRQCALLBACK_NO_DMA0];
            } else if (i >= 3 && i <= 6) {
                info = &OSi_IrqCallbackInfo[i - 3 + OSi_IRQCALLBACK_NO_TIMER0];
            } else if (i == 0) {
                info = &OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_VBLANK];
            } else {
                OS_IRQTable[i] = function;
            }
            if (info != NULL) {
                info->func = (void (*)(void *))function;
                info->arg = NULL;
                info->enable = TRUE;
            }
        }
        intrBit >>= 1;
    }
}

// Installs `callback`/`arg` as the timer's interrupt callback, unmasks the
// timer interrupt and only then marks the callback live.
//
// Each field is written through the timer slice of the array rather than
// through one slot pointer: that is what puts each field's address in the
// pool as its own relocated word and lets the shared `timerNo * 12` sit in
// the index register of all three stores.

void OSi_EnterTimerCallback(u32 timerNo, void (*callback)(void *), void *arg)
{
    OSi_TimerCallbackInfo[timerNo].func = callback;
    OSi_TimerCallbackInfo[timerNo].arg = arg;
    (void)OS_EnableIrqMask((OSIrqMask)(1 << (OS_IE_TIMER0_SHIFT + timerNo)));
    OSi_TimerCallbackInfo[timerNo].enable = TRUE;
}

// Atomically replaces REG_IE (0x04000210) and returns its previous value.
// FUN_022c4854 is the "read REG_IME and clear it" primitive; the restore is
// the inlined swap-back (the old IME read is loaded and discarded, exactly
// as the ROM does).
// NOTE: verify with --size 0x34, not funcs.json's 0x30 - the stated size
// excludes this function's own trailing pool word.

unsigned int FUN_022c4820(unsigned int mask) {
    volatile unsigned int *ie = (volatile unsigned int *)0x04000210;
    volatile unsigned short *ime = (volatile unsigned short *)0x04000208;
    unsigned short saved = FUN_022c4854();
    unsigned int old = *ie;
    unsigned short dummy;

    *ie = mask;
    dummy = *ime;
    *ime = saved;
    return old;
}

// Reads REG_IME (0x04000208), clears it, and returns the previous value -
// the standard "disable interrupts, remember old state" primitive; the
// matching restore is presumably a sibling that writes the value back.
// NOTE: verify with --size 0x18, not funcs.json's 0x14 - Ghidra's boundary
// excludes this function's own trailing pool word (see funcs.true_size).

unsigned short FUN_022c4854(void) {
    volatile unsigned short *ime = (volatile unsigned short *)0x04000208;
    unsigned short old = *ime;
    *ime = 0;
    return old;
}

// OS_EnableIrqMask: disables interrupts, ORs the requested bits into REG_IE
// (0x04000210), restores the previous REG_IME and returns the old REG_IE.
// The restore helper's own return value (the REG_IME read) is discarded here,
// which is why an otherwise dead ldrh survives.

unsigned int OS_EnableIrqMask(unsigned int mask)
{
    volatile unsigned int *ie = (volatile unsigned int *)0x04000210;
    volatile unsigned short *ime = (volatile unsigned short *)0x04000208;
    unsigned short e = FUN_022c4854();
    unsigned int old = *ie;
    unsigned short prev;
    *ie = old | mask;
    prev = *ime;
    *ime = e;
    return old;
}

// Same family as FUN_022c4820 / FUN_022c48e0, but the read-modify-write form:
// clears `mask` in REG_IE (0x04000210) and returns the previous REG_IE, with
// interrupts held off by FUN_022c4854 and the inlined swap-back (the old IME
// read is loaded and discarded, exactly as the ROM does). REG_IME is reached
// as REG_IE-8, so only one pool word is needed.
// NOTE: verify with --size 0x3c, not funcs.json's 0x38 - the boundary excludes
// this function's own trailing pool word.

unsigned int OS_DisableIrqMask(unsigned int mask) {
    volatile unsigned int *ie = (volatile unsigned int *)0x04000210;
    volatile unsigned short *ime = (volatile unsigned short *)0x04000208;
    unsigned short saved = FUN_022c4854();
    unsigned int old = *ie;
    unsigned short dummy;

    *ie = old & ~mask;
    dummy = *ime;
    *ime = saved;
    return old;
}
