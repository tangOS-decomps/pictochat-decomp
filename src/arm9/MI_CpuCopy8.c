// decomp: module=unk_autoload_0 addr=0x02337584 name=MI_CpuCopy8
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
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
