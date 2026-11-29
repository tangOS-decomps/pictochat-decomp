// decomp: module=arm7 addr=0x022c4738 name=OS_SetIrqFunction
// flags: -O4,s -noThumb
#include "include/nitro/os/interrupt.h"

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
