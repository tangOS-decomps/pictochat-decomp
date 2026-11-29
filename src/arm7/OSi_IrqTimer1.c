// decomp: module=arm7 addr=0x022c4694 name=OSi_IrqTimer1
// flags: -O4,s -noThumb

// Interrupt entry for timer 1: OSi_IrqCallback(5), called through
// its WRAM run address.

extern void FUN_037fc048(int index);
void OSi_IrqTimer1(void)
{
    FUN_037fc048(5);
}
