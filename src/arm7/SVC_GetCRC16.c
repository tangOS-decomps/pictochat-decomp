// decomp: module=arm7 addr=0x022c3d74 name=SVC_GetCRC16
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0xe (GetCRC16).

#pragma thumb on
asm void SVC_GetCRC16(void)
{
    swi 0xe
    bx lr
}
