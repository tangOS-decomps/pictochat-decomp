// decomp: module=arm7 addr=0x022c4684 name=OSi_IrqTimer0
// flags: -O4,s -noThumb

// Interrupt entry for timer 0: OSi_IrqCallback(4), called through
// its WRAM run address.

extern void FUN_037fc048(int index);
void OSi_IrqTimer0(void)
{
    FUN_037fc048(4);
}
