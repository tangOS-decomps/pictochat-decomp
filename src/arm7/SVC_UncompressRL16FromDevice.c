// decomp: module=arm7 addr=0x022c3d90 name=SVC_UncompressRL16FromDevice
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x15 (RLUnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressRL16FromDevice(void)
{
    swi 0x15
    bx lr
}
