// decomp: module=unk_autoload_0 addr=0x02332d32 name=SVC_CpuSetFast
#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm void SVC_CpuSetFast(const void *srcp, void *destp, u32 dmaCntData) {
    swi 0xc
    bx lr
}
