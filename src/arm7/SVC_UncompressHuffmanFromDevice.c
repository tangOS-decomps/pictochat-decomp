// flags: -O4,s
#include "include/nitro/os/systemCall.h"

// HAND-ASM PRIMITIVE: BIOS call 0x13 (HuffUnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressHuffmanFromDevice(const void *srcp, void *destp, u8 *tableBufp, const MIReadStreamCallbacks *callbacks)
{
    swi 0x13
    bx lr
}
