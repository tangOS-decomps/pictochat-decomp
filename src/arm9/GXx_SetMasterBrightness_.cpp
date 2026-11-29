//cpp
// decomp: module=unk_autoload_0 addr=0x02336404 name=GXx_SetMasterBrightness_
// Writes a MASTER_BRIGHT register: 0 turns it off, a positive level selects
// brighten (bit 14) and a negative one darken (bit 15) with the magnitude.

#pragma thumb on
extern "C" void GXx_SetMasterBrightness_(volatile unsigned short *reg, int brightness)
{
    if (brightness == 0) {
        *reg = 0;
        return;
    }
    if (brightness > 0) {
        *reg = (unsigned short)(brightness | 0x4000);
        return;
    }
    *reg = (unsigned short)(-brightness | 0x8000);
}
