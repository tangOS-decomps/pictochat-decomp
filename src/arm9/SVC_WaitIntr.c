// decomp: module=unk_autoload_0 addr=0x02332d14 name=SVC_WaitIntr
#include "include/nds/types.h"

#pragma thumb on
asm void SVC_WaitIntr(BOOL clear, u32 irqFlags) {
    mov r2, #0
    swi 4
    bx lr
}
