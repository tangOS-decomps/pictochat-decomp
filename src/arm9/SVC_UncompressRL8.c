// decomp: module=unk_autoload_0 addr=0x02332d52 name=SVC_UncompressRL8
#include "include/nds/types.h"

#pragma thumb on
asm void SVC_UncompressRL8(const void *srcp, void *destp) {
    swi 0x14
    bx lr
}
