// decomp: module=arm7 addr=0x022c3fe4 name=_ll_shl
// flags: -noThumb

// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit shift left (r0:r1 by r2 & 63).

asm void _ll_shl(void)
{
        ands    r2, r2, #0x3f
        bxeq    lr
        subs    r3, r2, #32
        bge     @high
        rsb     r3, r2, #32
        mov     r1, r1, lsl r2
        orr     r1, r1, r0, lsr r3
        mov     r0, r0, lsl r2
        bx      lr
@high:
        mov     r1, r0, lsl r3
        mov     r0, #0
        bx      lr
}
