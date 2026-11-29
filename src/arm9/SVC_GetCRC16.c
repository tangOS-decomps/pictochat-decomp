// decomp: module=unk_autoload_0 addr=0x02332d3a name=SVC_GetCRC16
#include "include/nitro/os/systemCall.h"

#pragma thumb on
asm u16 SVC_GetCRC16(u32 start, const void *datap, u32 size) {
    swi 0xe
    bx lr
}
