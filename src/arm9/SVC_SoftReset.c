// decomp: module=unk_autoload_0 addr=0x02332d0c name=SVC_SoftReset
#include "include/nds/types.h"

#pragma thumb on
asm void SVC_SoftReset(void) {
    swi 0
    bx lr
}
