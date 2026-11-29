// decomp: module=arm7 addr=0x022c3d7c name=SVC_UnpackBits
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x10 (BitUnPack).

#pragma thumb on
asm void SVC_UnpackBits(void)
{
    swi 0x10
    bx lr
}
