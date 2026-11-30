// decomp: module=unk_autoload_0 addr=0x02332d10 name=SVC_WaitByLoop
#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm void SVC_WaitByLoop(s32 count) {
    swi 0x3
    bx lr
}
