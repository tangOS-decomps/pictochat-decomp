// decomp: module=unk_autoload_0 addr=0x02331504 name=DC_FlushRange
// Writes back and invalidates the data cache lines covering [addr, addr+size),
// draining the write buffer before each one.
#include "include/nitro/os/cache.h"

asm void DC_FlushRange(const void *startAddr, u32 nBytes)
{
    mov r12, #0
    add r1, r1, r0
    bic r0, r0, #0x1f
loop:
    mcr p15, 0, r12, c7, c10, 4
    mcr p15, 0, r0, c7, c14, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt loop
    bx lr
}
