// decomp: module=unk_autoload_0 addr=0x02332d4e name=SVC_UncompressHuffmanFromDevice
#include "include/logo.h"
#include "include/nitro/os/systemCall.h"
#pragma thumb on
asm void SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp, const MIReadStreamCallbacks *callbacks) {
    swi 0x13
    bx lr
}
