// decomp: module=arm7 addr=0x022c3d68 name=SVC_CpuSet
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0xb (CpuSet).

#pragma thumb on
asm void SVC_CpuSet(void)
{
    swi 0xb
    bx lr
}
