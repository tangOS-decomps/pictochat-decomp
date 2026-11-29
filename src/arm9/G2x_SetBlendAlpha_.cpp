//cpp
// decomp: module=unk_autoload_0 addr=0x02336428 name=G2x_SetBlendAlpha_
// Writes BLDCNT (alpha effect, bit 6, with both target plane sets) and BLDALPHA
// (the two blend coefficients) in one 32-bit store.

#pragma thumb on
extern "C" void G2x_SetBlendAlpha_(unsigned int *reg, unsigned int plane1, unsigned int plane2,
                                   unsigned int ev1, unsigned int ev2)
{
    *reg = (0x40 | plane1) | (plane2 << 8) | ((ev2 << 8 | ev1) << 16);
}
