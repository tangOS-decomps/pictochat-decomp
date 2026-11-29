// decomp: module=unk_autoload_0 addr=0x02332d24 name=SVC_Div
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm s32 SVC_Div(s32 number, s32 denom) {
    swi 9
    bx lr
}
