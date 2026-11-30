// decomp: module=unk_autoload_0 addr=0x02330728 name=OS_SetIrqFunction
#include "include/os_irq.h"
#include "include/nitro/os/interrupt.h"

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
