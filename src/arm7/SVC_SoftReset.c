// decomp: module=arm7 addr=0x022c3d24 name=SVC_SoftReset
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0 (SoftReset).

#pragma thumb on
asm void SVC_SoftReset(void)
{
    swi 0
    bx lr
}
