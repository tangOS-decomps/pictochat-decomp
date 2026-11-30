// decomp: module=unk_autoload_0 addr=0x02331528 name=DC_WaitWriteBufferEmpty
#include "include/nitro/os/cache.h"

asm void DC_WaitWriteBufferEmpty(void){
    mov r0, #0
    mcr p15, 0, r0, c7, c10, 4
    bx lr
}
