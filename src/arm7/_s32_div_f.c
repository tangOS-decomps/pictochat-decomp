// decomp: module=arm7 addr=0x022c4014 name=_s32_div_f
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime signed 32-bit divide. Returns the
// quotient in r0 and the remainder in r1; the shift loop is a computed jump
// into a 32-step unrolled adcs/sublo ladder, which C cannot express.
#include "include/msl_runtime.h"

asm s32 _s32_div_f(s32 numerator, s32 denominator)
{
        eor     r12, r0, r1
        and     r12, r12, #0x80000000
        cmp     r0, #0
        rsblt   r0, r0, #0
        addlt   r12, r12, #1
        cmp     r1, #0
        rsblt   r1, r1, #0
        beq @L420c
        cmp     r0, r1
        movlo   r1, r0
        movlo   r0, #0
        blo @L420c
        mov     r2, #0x1c
        mov r3, r0, lsr #4
        cmp     r1, r3, lsr #12
        suble   r2, r2, #0x10
        movle r3, r3, lsr #0x10
        cmp     r1, r3, lsr #4
        suble   r2, r2, #8
        movle r3, r3, lsr #8
        cmp     r1, r3
        suble   r2, r2, #4
        movle r3, r3, lsr #4
        mov r0, r0, lsl r2
        rsb     r1, r1, #0
        adds    r0, r0, r0
        add     r2, r2, r2, lsl #1
        add     pc, pc, r2, lsl #2
        mov     r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        adcs    r3, r1, r3, lsl #1
        sublo   r3, r3, r1
        adcs    r0, r0, r0
        mov     r1, r3
@L420c:
        ands    r3, r12, #0x80000000
        rsbne   r0, r0, #0
        ands    r3, r12, #1
        rsbne   r1, r1, #0
        bx      lr
}
