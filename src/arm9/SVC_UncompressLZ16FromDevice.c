#include "include/nds/types.h"

#pragma thumb on
asm s32 SVC_UncompressLZ16FromDevice(const void *srcp, void *destp, const void *paramp, const void *callbacks) {
    swi 0x12
    bx lr
}
