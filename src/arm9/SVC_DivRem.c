#include "include/nds/types.h"

#pragma thumb on
asm s32 SVC_DivRem(s32 number, s32 denom) {
    swi 9
    mov r0, r1
    bx lr
}
