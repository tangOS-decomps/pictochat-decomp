// decomp: module=arm7 addr=0x022c4228 name=_u32_div_not_0_f
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime unsigned 32-bit divide for a
// divisor already known to be non-zero (the zero test two words earlier is
// the _u32_div_f entry). Quotient in r0, remainder in r1.
asm void _u32_div_not_0_f(void)
{
        cmp     r0, r1
        movlo   r1, r0
        movlo   r0, #0
        bxlo    lr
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
        bx      lr
}
