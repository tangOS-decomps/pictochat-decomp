// decomp: module=arm7 addr=0x022c6d2c name=OS_EnableInterrupts
// flags: -noThumb
#include "include/nitro/os/interrupt.h"

// HAND-ASM: clears the cpsr I bit and returns its old value.

asm unsigned int OS_EnableInterrupts(void)
{
        mrs     r0, cpsr
        bic     r1, r0, #0x80
        msr     cpsr_c, r1
        and     r0, r0, #0x80
        bx      lr
}
