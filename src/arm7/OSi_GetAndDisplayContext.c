// decomp: module=arm7 addr=0x022c6040 name=OSi_GetAndDisplayContext
// flags: -noThumb
#include "include/nitro/os/context.h"

// HAND-ASM: saves the exception context, then shows it.

asm void OSi_GetAndDisplayContext(void)
{
        stmfd   sp!, {r0, lr}
        bl      OSi_SetExContext
        bl      OSi_DisplayExContext
        ldmfd   sp!, {r0, lr}
        bx      lr
}
