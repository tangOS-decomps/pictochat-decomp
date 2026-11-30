// flags: -O4,s

// HAND-ASM PRIMITIVE: Thumb interworking call helper (bx r0).

#pragma thumb on
asm void __call_via_r0(void)
{
    bx r0
}
