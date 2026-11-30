// decomp: module=unk_autoload_0 addr=0x02332d42 name=SVC_UnpackBits
#include "include/logo.h"
#include "include/nitro/os/systemCall.h"
#pragma thumb on
asm void SVC_UnpackBits(const void *srcp, void *destp, const MIUnpackBitsParam *paramp) {
    swi 0x10
    bx lr
}
