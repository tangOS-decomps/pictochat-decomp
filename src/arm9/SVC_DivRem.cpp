// decomp: module=unk_autoload_0 addr=0x02332d28 name=SVC_DivRem
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm s32 SVC_DivRem(s32 number, s32 denom) {
    swi 9
    mov r0, r1
    bx lr
}
