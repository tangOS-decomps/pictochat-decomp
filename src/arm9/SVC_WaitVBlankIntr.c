#include "include/nds/types.h"

#pragma thumb on
asm void SVC_WaitVBlankIntr(void) {
    mov r2, #0
    swi 5
    bx lr
}
