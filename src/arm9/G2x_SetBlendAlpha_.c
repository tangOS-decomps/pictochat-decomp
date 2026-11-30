// decomp: module=unk_autoload_0 addr=0x02336428 name=G2x_SetBlendAlpha_
#include "include/screen_transition.h"
#include "include/nitro/gx/g2.h"
// Writes BLDCNT (alpha effect, bit 6, with both target plane sets) and BLDALPHA
// (the two blend coefficients) in one 32-bit store.

#pragma thumb on
void G2x_SetBlendAlpha_(u32 *ptr, int plane1, int plane2, int ev1, int ev2)
{
    *ptr = (u32)((0x40 | plane1) | (plane2 << 8) | ((ev2 << 8 | ev1) << 16));
}
