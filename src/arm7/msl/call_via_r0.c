// flags: -O4,s

#pragma push
// HAND-ASM PRIMITIVE: Thumb interworking call helper (bx r0).

#pragma thumb on
asm void __call_via_r0(void)
{
    bx r0
}
#pragma pop

#pragma push
#pragma thumb on

asm void __call_via_r3(void) {
    bx r3
}
#pragma pop
