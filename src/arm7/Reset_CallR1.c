// decomp: module=arm7 addr=0x022c04f0 name=Reset_CallR1
// flags: -noThumb

// HAND-ASM PRIMITIVE: calls the address in r1 (Reset_DoBoot uses it to reach a
// Thumb routine).

asm void Reset_CallR1(void)
{
        bx      r1
}
