// decomp: module=unk_autoload_0 addr=0x0233746c name=MIi_CpuClearFast
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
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
