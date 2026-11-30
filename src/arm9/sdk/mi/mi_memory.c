// flags: -O4,p -noThumb
#include "include/nitro/mi/memory.h"
#include "include/nds/types.h"

// Halfword fill of `size` bytes at `destp`. The SDK writes this one in
// assembly; the loop counter is compared signed (`lt`).

asm void MIi_CpuClear16(u16 data, void *destp, u32 size)
{
    mov     r3, #0
@loop:
    cmp     r3, r2
    strlth  r0, [r1, r3]
    addlt   r3, r3, #2
    blt     @loop
    bx      lr
}

// Halfword copy of `size` bytes from `srcp` to `destp`. The SDK writes this
// one in assembly; the loop counter is compared signed (`lt`).

asm void MIi_CpuCopy16(const void *srcp, void *destp, u32 size)
{
    mov     r12, #0
@loop:
    cmp     r12, r2
    ldrlth  r3, [r0, r12]
    strlth  r3, [r1, r12]
    addlt   r12, r12, #2
    blt     @loop
    bx      lr
}

// Runtime word-fill primitive. This was assembly in the original runtime.
asm void MIi_CpuClear32(u32 data, void *destp, u32 size)
{
    add ip, r1, r2
loop:
    cmp r1, ip
    stmltia r1!, {r0}
    blt loop
    bx lr
}

// HAND-ASM PRIMITIVE: NitroSDK word copy (src, dest, size). The SDK writes it
// in assembly with one-register ldmltia/stmltia moves, which the compiler
// never emits for a C copy loop (it gives ldrlt/strlt with post-increment).
asm void MIi_CpuCopy32(const void *src, void *dest, u32 size)
{
    add ip, r1, r2
loop:
    cmp r1, ip
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt loop
    bx lr
}

// HAND-ASM PRIMITIVE: NitroSDK fast word fill (data, dest, size): 32-byte
// eight-register stmltia bursts, then single words for the tail.
asm void MIi_CpuClearFast(u32 data, void *dest, u32 size)
{
    stmfd sp!, {r4, r5, r6, r7, r8, r9}
    add r9, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
    mov r2, r0
    mov r3, r2
    mov r4, r2
    mov r5, r2
    mov r6, r2
    mov r7, r2
    mov r8, r2
burst:
    cmp r1, ip
    stmltia r1!, {r0, r2, r3, r4, r5, r6, r7, r8}
    blt burst
tail:
    cmp r1, r9
    stmltia r1!, {r0}
    blt tail
    ldmfd sp!, {r4, r5, r6, r7, r8, r9}
    bx lr
}

// HAND-ASM PRIMITIVE: NitroSDK fast word copy (src, dest, size): 32-byte
// eight-register ldmltia/stmltia bursts, then single words for the tail.
asm void MIi_CpuCopyFast(const void *src, void *dest, u32 size)
{
    stmfd sp!, {r4, r5, r6, r7, r8, r9, r10}
    add r10, r1, r2
    mov ip, r2, lsr #5
    add ip, r1, ip, lsl #5
burst:
    cmp r1, ip
    ldmltia r0!, {r2, r3, r4, r5, r6, r7, r8, r9}
    stmltia r1!, {r2, r3, r4, r5, r6, r7, r8, r9}
    blt burst
tail:
    cmp r1, r10
    ldmltia r0!, {r2}
    stmltia r1!, {r2}
    blt tail
    ldmfd sp!, {r4, r5, r6, r7, r8, r9, r10}
    bx lr
}

// HAND-ASM PRIMITIVE: NitroSDK byte fill (dest, data, size) built from
// halfword and word stores; the alignment prologue with several mid-function
// bx lr exits is the SDK's assembly, not compiler output.
asm void MI_CpuFill8(void *dest, u8 data, u32 size)
{
    cmp r2, #0
    bxeq lr
    tst r0, #1
    beq L_233751c
    ldrh ip, [r0, #-1]
    and ip, ip, #0xff
    orr r3, ip, r1, lsl #8
    strh r3, [r0, #-1]
    add r0, r0, #1
    subs r2, r2, #1
    bxeq lr
L_233751c:
    cmp r2, #2
    blo L_2337564
    orr r1, r1, r1, lsl #8
    tst r0, #2
    beq L_233753c
    strh r1, [r0], #2
    subs r2, r2, #2
    bxeq lr
L_233753c:
    orr r1, r1, r1, lsl #16
    bics r3, r2, #3
    beq L_233755c
    sub r2, r2, r3
    add ip, r3, r0
L_2337550:
    str r1, [r0], #4
    cmp r0, ip
    blo L_2337550
L_233755c:
    tst r2, #2
    strneh r1, [r0], #2
L_2337564:
    tst r2, #1
    bxeq lr
    ldrh r3, [r0]
    and r3, r3, #0xff00
    and r1, r1, #0xff
    orr r1, r1, r3
    strh r1, [r0]
    bx lr
}

// HAND-ASM PRIMITIVE: NitroSDK byte copy (src, dest, size) built from
// halfword and word moves, with a byte-shifting path for mismatched
// alignment and several mid-function bx lr exits (the SDK's assembly).
asm void MI_CpuCopy8(const void *src, void *dest, u32 size)
{
    cmp r2, #0
    bxeq lr
    tst r1, #1
    beq L_23375c4
    ldrh ip, [r1, #-1]
    and ip, ip, #0xff
    tst r0, #1
    ldrneh r3, [r0, #-1]
    movne r3, r3, lsr #8
    ldreqh r3, [r0]
    orr r3, ip, r3, lsl #8
    strh r3, [r1, #-1]
    add r0, r0, #1
    add r1, r1, #1
    subs r2, r2, #1
    bxeq lr
L_23375c4:
    eor ip, r1, r0
    tst ip, #1
    beq L_2337618
    bic r0, r0, #1
    ldrh ip, [r0], #2
    mov r3, ip, lsr #8
    subs r2, r2, #2
    blo L_23375fc
L_23375e4:
    ldrh ip, [r0], #2
    orr ip, r3, ip, lsl #8
    strh ip, [r1], #2
    mov r3, ip, lsr #0x10
    subs r2, r2, #2
    bhs L_23375e4
L_23375fc:
    tst r2, #1
    bxeq lr
    ldrh ip, [r1]
    and ip, ip, #0xff00
    orr ip, ip, r3
    strh ip, [r1]
    bx lr
L_2337618:
    tst ip, #2
    beq L_2337644
    bics r3, r2, #1
    beq L_2337690
    sub r2, r2, r3
    add ip, r3, r1
L_2337630:
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    cmp r1, ip
    blo L_2337630
    b L_2337690
L_2337644:
    cmp r2, #2
    blo L_2337690
    tst r1, #2
    beq L_2337664
    ldrh r3, [r0], #2
    strh r3, [r1], #2
    subs r2, r2, #2
    bxeq lr
L_2337664:
    bics r3, r2, #3
    beq L_2337684
    sub r2, r2, r3
    add ip, r3, r1
L_2337674:
    ldr r3, [r0], #4
    str r3, [r1], #4
    cmp r1, ip
    blo L_2337674
L_2337684:
    tst r2, #2
    ldrneh r3, [r0], #2
    strneh r3, [r1], #2
L_2337690:
    tst r2, #1
    bxeq lr
    ldrh r2, [r1]
    ldrh r0, [r0]
    and r2, r2, #0xff00
    and r0, r0, #0xff
    orr r0, r2, r0
    strh r0, [r1]
    bx lr
}
