// decomp: module=unk_autoload_0 addr=0x02332d20 name=SVC_Halt
#include "include/nds/types.h"
#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm void SVC_Halt(void) {
    swi 6
    bx lr
}
