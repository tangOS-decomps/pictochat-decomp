// decomp: module=arm7 addr=0x022c4654 name=OSi_IrqDma1
// flags: -O4,s -noThumb

// Interrupt entry for DMA channel 1: OSi_IrqCallback(1), called through its
// WRAM run address.

extern void FUN_037fc048(int index);
void OSi_IrqDma1(void)
{
    FUN_037fc048(1);
}
