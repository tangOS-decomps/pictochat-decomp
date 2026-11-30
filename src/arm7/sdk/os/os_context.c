// flags: -O4,p -noThumb
#include "include/nitro/os/context.h"

// HAND-ASM PRIMITIVE: The SDK context initialiser is an asm routine. It seeds a
// fresh OSContext: pc+4, the SVC stack top, an 8-byte aligned sp below the
// 0x40-byte SVC stack, Thumb or ARM system mode from bit 0 of the entry, and
// zeroes r0-r12 and lr.

asm void OS_InitContext(OSContext *context, void (*newpc)(void *), void *newsp)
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

asm int OS_SaveContext(OSContext *context)
{
    add r1, r0, #0
    mrs r2, cpsr
    str r2, [r1], #4
    mov r0, #0xd3
    msr cpsr_c, r0
    str sp, [r1, #0x40]
    msr cpsr_c, r2
    mov r0, #1
    stmia r1, {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, r12, sp, lr}
    add r0, pc, #8
    str r0, [r1, #0x3c]
    mov r0, #0
    bx lr
}

//
// Exception-return / context-restore primitive.  Takes the saved context block
// in r0: switches into SVC mode with IRQ+FIQ masked, reloads SPSR from the
// first word, restores the exception mode's own sp/lr from +0x40/+0x3c, then
// bulk-restores the user-bank registers r0-lr with an `ldm ^` and returns to
// the interrupted instruction with `subs pc, lr, #4`.
//
// HAND-ASM PRIMITIVE: byte-faithful asm-block match.  This was assembly in the
// original (CPSR/SPSR bank switching, user-bank ldm, and an S-bit pc write have
// no C spelling at all), so the asm block is the faithful source, not a
// transcription of a compiled function.  Counts as matched under the
// asm-primitive policy - cf. src/arm7/OS_DisableInterrupts_IrqAndFiq.c.

asm void OS_LoadContext(OSContext *context)
{
    mrs     r1, cpsr
    bic     r1, r1, #0x1f
    orr     r1, r1, #0xd3
    msr     cpsr_c, r1
    ldr     r1, [r0], #4
    msr     spsr_fsxc, r1
    ldr     sp, [r0, #0x40]
    ldr     lr, [r0, #0x3c]
    ldmia   r0, {r0-lr}^
    mov     r0, r0
    subs    pc, lr, #4
}
