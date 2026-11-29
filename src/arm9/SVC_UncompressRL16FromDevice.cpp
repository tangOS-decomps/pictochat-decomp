// decomp: module=unk_autoload_0 addr=0x02332d56 name=SVC_UncompressRL16FromDevice
#include "include/nds/types.h"

#pragma thumb on
extern "C" asm s32 SVC_UncompressRL16FromDevice(const void *srcp, void *destp, const void *paramp, const void *callbacks) {
    swi 0x15
    bx lr
}
