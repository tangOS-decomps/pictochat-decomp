#include "include/nds/types.h"

#pragma thumb on
asm void SVC_SoftReset(void) {
    swi 0
    bx lr
}
