// decomp: module=arm7 addr=0x022c4404 name=_ull_shr
// flags: -noThumb

// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit logical shift right
// (r0:r1 by r2 & 63).

asm void _ull_shr(void)
{
        ands    r2, r2, #0x3f
        bxeq    lr
        subs    r3, r2, #32
        bge     @low
        rsb     r3, r2, #32
        mov     r0, r0, lsr r2
        orr     r0, r0, r1, lsl r3
        mov     r1, r1, lsr r2
        bx      lr
@low:
        mov     r0, r1, lsr r3
        mov     r1, #0
        bx      lr
}
