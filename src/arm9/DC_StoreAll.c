// decomp: module=unk_autoload_0 addr=0x0233146c name=DC_StoreAll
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
