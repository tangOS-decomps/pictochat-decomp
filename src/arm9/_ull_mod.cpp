//cpp
// decomp: module=unk_autoload_0 addr=0x02335db0 name=_ull_mod
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned modulo (r4 = 1
// returns the remainder; _ll_udiv enters at the orrs with r4 = 0). When both
// high words are zero it divides with _u32_div_not_0_f; otherwise it branches
// into the shared 64-bit shift-subtract loop inside _ll_sdiv, which has no
// symbol of its own, so that branch is kept as its raw instruction word.
extern "C" void _u32_div_not_0_f(void);

extern "C" asm void _ull_mod(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #1
    orrs r5, r3, r2
    bne nonzero
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
nonzero:
    orrs r5, r1, r3
    DCD 0x1affffa5
    mov r1, r2
    bl _u32_div_not_0_f
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}
