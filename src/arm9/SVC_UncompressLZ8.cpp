// decomp: module=unk_autoload_0 addr=0x02332d46 name=SVC_UncompressLZ8
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm void SVC_UncompressLZ8(const void *srcp, void *destp) {
    swi 0x11
    bx lr
}
