// flags: -O4,p -noThumb
#include "include/nitro/cp/context.h"

//
// Saves the DIV/SQRT hardware-unit register context. FUN_02331148 calls this
// while saving a CPU context, and CPi_RestoreContext is its inverse restore primitive.
// The block transfers and fixed hardware-register ordering are the primitive's
// specification, so this is kept in its original assembly form.

asm void CP_SaveContext(CPContext *context)
{
    ldr     r1, [pc, #0x34]
    stmdb   sp!, {r4}
    ldmia   r1, {r2, r3, r4, r12}
    stmia   r0!, {r2, r3, r4, r12}
    ldrh    r12, [r1, #-0x10]
    add     r1, r1, #0x28
    ldmia   r1, {r2, r3}
    stmia   r0!, {r2, r3}
    and     r12, r12, #3
    ldrh    r2, [r1, #-8]
    strh    r12, [r0]
    and     r2, r2, #1
    strh    r2, [r0, #2]
    ldmia   sp!, {r4}
    bx      lr
    DCD     0x04000290
}

// Restores the DIV/SQRT unit registers saved by CP_SaveContext: the divider
// operands, the control registers, then the square-root parameter.
asm void CPi_RestoreContext(const CPContext *context)
{
    stmdb   sp!, {r4}
    ldr     r1, [pc, #0x2c]
    ldmia   r0, {r2, r3, r4, r12}
    stmia   r1, {r2, r3, r4, r12}
    ldrh    r2, [r0, #0x18]
    ldrh    r3, [r0, #0x1a]
    strh    r2, [r1, #-0x10]
    strh    r3, [r1, #0x20]
    add     r0, r0, #0x10
    add     r1, r1, #0x28
    ldmia   r0, {r2, r3}
    stmia   r1, {r2, r3}
    ldmia   sp!, {r4}
    bx      lr
    DCD     0x04000290
}
