// decomp: module=unk_autoload_0 addr=0x02336018 name=_u32_div_f
// flags: -noThumb
// HAND-ASM PRIMITIVE: Metrowerks runtime unsigned 32-bit divide entry. A zero
// divisor returns at once; otherwise it falls through into _u32_div_not_0_f,
// which returns the quotient in r0 and the remainder in r1.
asm unsigned int _u32_div_f(unsigned int numerator, unsigned int denominator)
{
    cmp r1, #0
    bxeq lr
}
