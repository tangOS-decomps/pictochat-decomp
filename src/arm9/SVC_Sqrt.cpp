// decomp: module=unk_autoload_0 addr=0x02332d36 name=SVC_Sqrt
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm u16 SVC_Sqrt(u32 src) {
    swi 0xd
    bx lr
}
