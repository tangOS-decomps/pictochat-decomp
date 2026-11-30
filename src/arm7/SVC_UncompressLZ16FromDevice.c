// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x12 (LZ77UnCompReadByCallback).

#pragma thumb on
asm void SVC_UncompressLZ16FromDevice(void)
{
    swi 0x12
    bx lr
}
