// decomp: module=arm7 addr=0x022c3f7c name=_ll_udiv
// decomp: module=arm7 addr=0x022c3f88 name=_ull_mod
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned divide (_ll_udiv)
// and remainder (_ull_mod, r4 = 1 returns the remainder). _ll_udiv only sets
// r4 = 0 and jumps into _ull_mod's shared body. Both cross-function branches
// (b 0x022c3f90 into _ull_mod, and bne 0x022c3e40 into the 64-bit loop inside
// _ll_sdiv when either high word is set) have no label to name, so they are
// kept as raw instruction words.
extern void _u32_div_not_0_f(void);

asm void _ll_udiv(void)
{
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        mov     r4, #0
        DCD     0xea000001
}

asm void _ull_mod(void)
{
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        mov     r4, #1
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
