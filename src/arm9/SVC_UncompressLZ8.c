#include "include/nds/types.h"

#pragma thumb on
asm void SVC_UncompressLZ8(const void *srcp, void *destp) {
    swi 0x11
    bx lr
}
