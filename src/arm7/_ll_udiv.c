// decomp: module=arm7 addr=0x022c3f7c name=_ll_udiv
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned divide (_ll_udiv),
// with the _ull_mod entry three words in (r4 = 1 returns the remainder). When
// either high word is set it branches into the shared 64-bit shift-subtract
// loop inside _ll_sdiv at 0x022c3e40, which has no symbol of its own, so that
// branch is kept as its raw instruction word (bne 0x022c3e40).
extern void _u32_div_not_0_f(void);

asm void _ll_udiv(void)
{
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        mov     r4, #0
        b       @common
        // _ull_mod enters here.
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        mov     r4, #1
@common:
        orrs    r5, r3, r2
        bne     @nonzero
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
@nonzero:
        orrs    r5, r1, r3
        DCD     0x1affffa5
        mov     r1, r2
        bl      _u32_div_not_0_f
        cmp     r4, #0
        movne   r0, r1
        mov     r1, #0
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
}
