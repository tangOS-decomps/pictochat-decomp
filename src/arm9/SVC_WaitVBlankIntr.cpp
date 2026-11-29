// decomp: module=unk_autoload_0 addr=0x02332d1a name=SVC_WaitVBlankIntr
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm void SVC_WaitVBlankIntr(void) {
    mov r2, #0
    swi 5
    bx lr
}
