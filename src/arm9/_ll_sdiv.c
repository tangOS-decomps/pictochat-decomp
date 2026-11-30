// decomp: module=unk_autoload_0 addr=0x02335bf4 name=_ll_sdiv
// flags: -noThumb
#include "include/nds/types.h"
#include "include/os_message.h"
#include "include/msl_runtime.h"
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
