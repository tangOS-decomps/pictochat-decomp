// decomp: module=arm7 addr=0x022c3d8c name=SVC_UncompressRL8
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x14 (RLUnCompWram).

#pragma thumb on
asm void SVC_UncompressRL8(void)
{
    swi 0x14
    bx lr
}
