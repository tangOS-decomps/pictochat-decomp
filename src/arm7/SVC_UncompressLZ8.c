// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x11 (LZ77UnCompWram).

#pragma thumb on
asm void SVC_UncompressLZ8(void)
{
    swi 0x11
    bx lr
}
