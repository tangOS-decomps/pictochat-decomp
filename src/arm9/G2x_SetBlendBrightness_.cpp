//cpp
// decomp: module=unk_autoload_0 addr=0x02336444 name=G2x_SetBlendBrightness_
// Contributed by opie-x (TangOS Discord): AI-assisted candidate (local
// checkpoints/final-v1 model), verified byte-exact via tools/match.py.
// Writes BLDCNT with the brighten (0x80) or darken (0xc0) effect for `plane`
// and BLDY with the brightness magnitude.
extern "C" void G2x_SetBlendBrightness_(unsigned short *reg, int plane, int brightness)
{
    if (brightness < 0) {
        reg[0] = 0xc0 | plane;
        reg[2] = -brightness;
    } else {
        reg[0] = 0x80 | plane;
        reg[2] = brightness;
    }
}
