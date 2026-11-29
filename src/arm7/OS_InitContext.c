// decomp: module=arm7 addr=0x022c55bc name=OS_InitContext
// flags: -noThumb
// HAND-ASM PRIMITIVE: The SDK context initialiser is an asm routine. It seeds a
// fresh OSContext: pc+4, the SVC stack top, an 8-byte aligned sp below the
// 0x40-byte SVC stack, Thumb or ARM system mode from bit 0 of the entry, and
// zeroes r0-r12 and lr.
#include "include/nitro/os/context.h"

asm void OS_InitContext(void *context, unsigned long newpc, unsigned long newsp)
{
        add     r1, r1, #4
        str     r1, [r0, #0x40]
        str     r2, [r0, #0x44]
        sub     r2, r2, #0x40
        tst     r2, #4
        subne   r2, r2, #4
        str     r2, [r0, #0x38]
        ands    r1, r1, #1
        movne   r1, #0x3f
        moveq   r1, #0x1f
        str     r1, [r0]
        mov     r1, #0
        str     r1, [r0, #4]
        str     r1, [r0, #8]
        str     r1, [r0, #0xc]
        str     r1, [r0, #0x10]
        str     r1, [r0, #0x14]
        str     r1, [r0, #0x18]
        str     r1, [r0, #0x1c]
        str     r1, [r0, #0x20]
        str     r1, [r0, #0x24]
        str     r1, [r0, #0x28]
        str     r1, [r0, #0x2c]
        str     r1, [r0, #0x30]
        str     r1, [r0, #0x34]
        str     r1, [r0, #0x3c]
        bx      lr
}
