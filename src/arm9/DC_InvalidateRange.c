// decomp: module=unk_autoload_0 addr=0x023314cc name=DC_InvalidateRange
#include "include/nitro/os/cache.h"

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
