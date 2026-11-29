// decomp: module=unk_autoload_0 addr=0x02337454 name=MIi_CpuCopy32
// flags: -noThumb
#include "include/nds/types.h"
#include "include/nitro/mi/memory.h"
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
