#include "include/nds/types.h"

#pragma thumb on
asm BOOL SVC_IsMmemExpanded(void) {
    swi 0xf
    bx lr
}
