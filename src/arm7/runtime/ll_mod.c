// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime signed 64-bit divide (_ll_sdiv) and
// remainder (_ll_mod). _ll_mod sets bit 0 of r4 to ask for the remainder and
// jumps into _ll_sdiv past its own r4 setup; that cross-function branch has
// no label to name, so it is kept as its raw instruction word (b 0x022c3ddc).
// The 64-bit shift-subtract loop at @unsigned is also entered by _ull_mod.
// The two words after the `b @sign` are unreachable in the ROM as well.
#include "include/os_message.h"
#include "include/msl_runtime.h"

asm void _ll_mod(void)
{
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        mov     r4, r1
        orr     r4, r4, #1
        DCD     0xea000003
}

asm void _ll_sdiv(void)
{
        stmdb   sp!, {r4, r5, r6, r7, r11, r12, lr}
        eor     r4, r1, r3
        mov     r4, r4, asr #1
        mov     r4, r4, lsl #1
        // _ll_mod enters here with r4 = (dividend high | 1).
        orrs    r5, r3, r2
        bne     @nonzero
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
@nonzero:
        mov     r5, r0, lsr #31
        add     r5, r5, r1
        mov     r6, r2, lsr #31
        add     r6, r6, r3
        orrs    r6, r5, r6
        bne     @wide
        mov     r1, r2
        bl      _s32_div_f
        ands    r4, r4, #1
        movne   r0, r1
        mov     r1, r0, asr #31
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
@wide:
        cmp     r1, #0
        bge     @absDivisor
        rsbs    r0, r0, #0
        rsc     r1, r1, #0
@absDivisor:
        cmp     r3, #0
        bge     @unsigned
        rsbs    r2, r2, #0
        rsc     r3, r3, #0
@unsigned:
        // _ull_mod / _ll_udiv join here for 64-bit operands.
        orrs    r5, r1, r0
        beq     @zero
        mov     r5, #0
        mov     r6, #1
        cmp     r3, #0
        bmi     @alignDividend
@shiftDivisor:
        add     r5, r5, #1
        adds    r2, r2, r2
        adcs    r3, r3, r3
        bpl     @shiftDivisor
        add     r6, r6, r5
@alignDividend:
        cmp     r1, #0
        blt     @start
@shiftDividend:
        cmp     r6, #1
        beq     @start
        sub     r6, r6, #1
        adds    r0, r0, r0
        adcs    r1, r1, r1
        bpl     @shiftDividend
@start:
        mov     r7, #0
        mov     r12, #0
        mov     r11, #0
        b       @subtract
@setBit:
        orr     r12, r12, #1
@nextBit:
        subs    r6, r6, #1
        beq     @done
        adds    r0, r0, r0
        adcs    r1, r1, r1
        adcs    r7, r7, r7
@subtract:
        subs    r0, r0, r2
        sbcs    r1, r1, r3
        sbcs    r7, r7, #0
        adds    r12, r12, r12
        adc     r11, r11, r11
        cmp     r7, #0
        bge     @setBit
@restoreLoop:
        subs    r6, r6, #1
        beq     @restore
        adds    r0, r0, r0
        adcs    r1, r1, r1
        adc     r7, r7, r7
        adds    r0, r0, r2
        adcs    r1, r1, r3
        adc     r7, r7, #0
        adds    r12, r12, r12
        adc     r11, r11, r11
        cmp     r7, #0
        bge     @setBit
        b       @restoreLoop
@restore:
        adds    r0, r0, r2
        adc     r1, r1, r3
@done:
        ands    r7, r4, #1
        moveq   r0, r12
        moveq   r1, r11
        beq     @sign
        subs    r7, r5, #32
        movge   r0, r1, lsr r7
        bge     @highOnly
        rsb     r7, r5, #32
        mov     r0, r0, lsr r5
        orr     r0, r0, r1, lsl r7
        mov     r1, r1, lsr r5
        b       @sign
        mov     r0, r1, lsr r7
        mov     r1, #0
@sign:
        cmp     r4, #0
        blt     @negate
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
@negate:
        rsbs    r0, r0, #0
        rsc     r1, r1, #0
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
@zero:
        mov     r0, #0
@highOnly:
        mov     r1, #0
        cmp     r4, #0
        blt     @negate
        ldmia   sp!, {r4, r5, r6, r7, r11, r12, lr}
        bx      lr
}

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
