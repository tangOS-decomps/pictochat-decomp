// decomp: module=unk_autoload_0 addr=0x02332d3e name=SVC_IsMmemExpanded
#include "include/nds/types.h"

#pragma thumb on
asm BOOL SVC_IsMmemExpanded(void) {
    swi 0xf
    bx lr
}
