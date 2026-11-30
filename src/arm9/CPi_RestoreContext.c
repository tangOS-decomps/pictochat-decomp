// decomp: module=unk_autoload_0 addr=0x02338ac8 name=CPi_RestoreContext
// flags: -noThumb
#include "include/nitro/cp/context.h"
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
