#include "include/nds/types.h"

#pragma thumb on
asm u16 SVC_Sqrt(u32 src) {
    swi 0xd
    bx lr
}
