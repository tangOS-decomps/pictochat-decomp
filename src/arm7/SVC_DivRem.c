// decomp: module=arm7 addr=0x022c3d62 name=SVC_DivRem
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 9 (Div), returns the remainder.

#pragma thumb on
asm void SVC_DivRem(void)
{
    swi 9
    add r0, r1, #0
    bx lr
}
