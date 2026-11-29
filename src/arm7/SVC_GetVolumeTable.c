// decomp: module=arm7 addr=0x022c3db0 name=SVC_GetVolumeTable
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0x1c (GetVolumeTable).

#pragma thumb on
asm void SVC_GetVolumeTable(void)
{
    swi 0x1c
    bx lr
}
