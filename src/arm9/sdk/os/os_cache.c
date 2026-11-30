// flags: -O4,p -noThumb
#include "include/sys_sync.h"
#include "include/nitro/os/cache.h"

asm void DC_StoreAll(void){
    mov r1, #0
outer:
    mov r0, #0
seg:
    orr r2, r1, r0
    mcr p15, 0, r2, c7, c10, 2
    add r0, r0, #0x20
    cmp r0, #0x400
    blt seg
    add r1, r1, #0x40000000
    cmp r1, #0
    bne outer
    bx lr
}

// Writes back and invalidates every data cache line (4 ways x 32 sets),
// draining the write buffer before each one.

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

asm void DC_InvalidateRange(void *startAddr, u32 nBytes){
    add r1, r1, r0
    bic r0, r0, #0x1f
loop:
    mcr p15, 0, r0, c7, c6, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt loop
    bx lr
}

asm void DC_StoreRange(const void *startAddr, u32 nBytes){
    add r1, r1, r0
    bic r0, r0, #0x1f
loop:
    mcr p15, 0, r0, c7, c10, 1
    add r0, r0, #0x20
    cmp r0, r1
    blt loop
    bx lr
}

// Writes back and invalidates the data cache lines covering [addr, addr+size),
// draining the write buffer before each one.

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

asm void DC_WaitWriteBufferEmpty(void){
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
}
