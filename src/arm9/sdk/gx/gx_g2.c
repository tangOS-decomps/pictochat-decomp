// flags: -O4,p
#include "include/screen_transition.h"
#include "include/nitro/gx/g2.h"

#pragma push
// Writes BLDCNT (alpha effect, bit 6, with both target plane sets) and BLDALPHA
// (the two blend coefficients) in one 32-bit store.

#pragma thumb on
void G2x_SetBlendAlpha_(u32 *ptr, int plane1, int plane2, int ev1, int ev2)
{
    *ptr = (u32)((0x40 | plane1) | (plane2 << 8) | ((ev2 << 8 | ev1) << 16));
}
#pragma pop

// Contributed by opie-x (TangOS Discord): AI-assisted candidate (local
// checkpoints/final-v1 model), verified byte-exact via tools/match.py.
// Writes BLDCNT with the brighten (0x80) or darken (0xc0) effect for `plane`
// and BLDY with the brightness magnitude.
void G2x_SetBlendBrightness_(u16 *ptr, int plane, int brightness)
{
    if (brightness < 0) {
        ptr[0] = 0xc0 | plane;
        ptr[2] = -brightness;
    } else {
        ptr[0] = 0x80 | plane;
        ptr[2] = brightness;
    }
}
