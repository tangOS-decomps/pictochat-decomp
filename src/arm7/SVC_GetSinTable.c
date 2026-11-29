// decomp: module=arm7 addr=0x022c3d94 name=SVC_GetSinTable
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x1a (GetSineTable).

#pragma thumb on
asm void SVC_GetSinTable(void)
{
    swi 0x1a
    bx lr
}
