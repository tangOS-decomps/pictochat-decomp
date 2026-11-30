#include "include/nds/types.h"

#pragma thumb on
asm s32 SVC_UncompressRL16FromDevice(const void *srcp, void *destp, const void *paramp, const void *callbacks) {
    swi 0x15
    bx lr
}
