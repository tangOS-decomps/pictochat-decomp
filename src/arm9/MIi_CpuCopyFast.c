// decomp: module=unk_autoload_0 addr=0x023374b8 name=MIi_CpuCopyFast
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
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
