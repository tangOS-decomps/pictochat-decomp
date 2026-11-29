// decomp: module=arm7 addr=0x022da03c name=WlWork_GetTxPendingBit
// flags: -noThumb

// Returns the requested bit of the flag word at +0x52e, shifted down to 0/1 -
// the WlWork_GetStationFlag shape against a different field. The shift is ARITHMETIC in
// the ROM, so the value is read through `int`.

unsigned int WlWork_GetTxPendingBit(unsigned int bit)
{
    return ((int)*(unsigned short *)(*(int *)0x0380fff4 + 0x52e) >> bit) & 1;
}
