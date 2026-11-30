// flags: -O4,p -noThumb
#include "include/nds/types.h"
#include "include/os_message.h"
#include "include/msl_runtime.h"

// HAND-ASM PRIMITIVE: Metrowerks runtime signed 64-bit modulo entry. It sets
// r4 to the dividend's sign with bit 0 set (return the remainder) and joins
// _ll_sdiv just after its own sign setup; that branch was resolved inside the
// original library object and carries no relocation, so it is a raw word.
asm void _ll_mod(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, r1
    orr r4, r4, #1
    DCD 0xea000003
}

// HAND-ASM PRIMITIVE: Metrowerks runtime signed 64-bit divide. r4 carries the
// result sign in bit 31 and, when _ll_mod enters with bit 0 set, asks for the
// remainder instead of the quotient. Small operands go through _s32_div_f;
// the rest use a 64-bit shift-subtract loop that _ull_mod also branches into.

asm void _ll_sdiv(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
    orrs r5, r3, r2
    bne L_2335c14
    ldmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_2335c14:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne L_2335c48
    mov r1, r2
    bl _s32_div_f
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_2335c48:
    cmp r1, #0
    bge L_2335c58
    rsbs r0, r0, #0
    rsc r1, r1, #0
L_2335c58:
    cmp r3, #0
    bge L_2335c68
    rsbs r2, r2, #0
    rsc r3, r3, #0
L_2335c68:
    orrs r5, r1, r0
    beq L_2335d8c
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi L_2335c94
L_2335c80:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl L_2335c80
    add r6, r6, r5
L_2335c94:
    cmp r1, #0
    blt L_2335cb4
L_2335c9c:
    cmp r6, #1
    beq L_2335cb4
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl L_2335c9c
L_2335cb4:
    mov r7, #0
    mov ip, #0
    mov r11, #0
    b L_2335cdc
L_2335cc4:
    orr ip, ip, #1
    subs r6, r6, #1
    beq L_2335d34
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
L_2335cdc:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge L_2335cc4
L_2335cf8:
    subs r6, r6, #1
    beq L_2335d2c
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds ip, ip, ip
    adc r11, r11, r11
    cmp r7, #0
    bge L_2335cc4
    b L_2335cf8
L_2335d2c:
    adds r0, r0, r2
    adc r1, r1, r3
L_2335d34:
    ands r7, r4, #1
    moveq r0, ip
    moveq r1, r11
    beq L_2335d6c
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge L_2335d90
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b L_2335d6c
    mov r0, r1, lsr r7
    mov r1, #0
L_2335d6c:
    cmp r4, #0
    blt L_2335d7c
    ldmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_2335d7c:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
L_2335d8c:
    mov r0, #0
L_2335d90:
    mov r1, #0
    cmp r4, #0
    blt L_2335d7c
    ldmfd sp!, {r4, r5, r6, r7, r11, ip, lr}
    bx lr
}

// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned divide entry. It
// clears the remainder flag in r4 and joins the shared body two words into
// _ull_mod; that branch was resolved inside the original library object and
// carries no relocation, so it is kept as its raw instruction word.
asm void _ll_udiv(void)
{
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #0
    DCD 0xea000001
}

// HAND-ASM PRIMITIVE: Metrowerks runtime 64-bit unsigned modulo (r4 = 1
// returns the remainder; _ll_udiv enters at the orrs with r4 = 0). When both
// high words are zero it divides with _u32_div_not_0_f; otherwise it branches
// into the shared 64-bit shift-subtract loop inside _ll_sdiv, which has no
// symbol of its own, so that branch is kept as its raw instruction word.
void _u32_div_not_0_f(void);

asm void _ull_mod(void)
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
