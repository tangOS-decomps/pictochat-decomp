// decomp: module=arm7 addr=0x022c3d46 name=SVC_Sleep
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 7 (Sleep).

#pragma thumb on
asm void SVC_Sleep(void)
{
    swi 7
    bx lr
}
