// decomp: module=arm7 addr=0x022c3d70 name=SVC_Sqrt
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0xd (Sqrt).

#pragma thumb on
asm void SVC_Sqrt(void)
{
    swi 0xd
    bx lr
}
