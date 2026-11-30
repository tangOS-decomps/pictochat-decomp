// decomp: module=unk_autoload_0 addr=0x023374f0 name=MI_CpuFill8
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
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
