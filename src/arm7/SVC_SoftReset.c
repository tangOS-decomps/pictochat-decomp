// flags: -O4,s

// HAND-ASM PRIMITIVE: BIOS call 0 (SoftReset).

#pragma thumb on
asm void SVC_SoftReset(void)
{
    swi 0
    bx lr
}
