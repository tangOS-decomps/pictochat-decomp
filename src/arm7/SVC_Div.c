// decomp: module=arm7 addr=0x022c3d5e name=SVC_Div
// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 9 (Div), returns the quotient.

#pragma thumb on
asm void SVC_Div(void)
{
    swi 9
    bx lr
}
