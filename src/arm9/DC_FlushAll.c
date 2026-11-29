// decomp: module=unk_autoload_0 addr=0x02331498 name=DC_FlushAll
// Writes back and invalidates every data cache line (4 ways x 32 sets),
// draining the write buffer before each one.
#include "include/nitro/os/cache.h"

asm void DC_FlushAll(void)
{
    mov r12, #0
    mov r1, #0
outer:
    mov r0, #0
seg:
    orr r2, r1, r0
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r2, c7, c14, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt seg
    add r1, r1, #0x40000000
    cmp r1, #0
    bne outer
    bx lr
}
