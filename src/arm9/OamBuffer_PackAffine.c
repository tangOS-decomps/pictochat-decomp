// decomp: module=unk_autoload_0 addr=0x02320c28 name=OamBuffer_PackAffine
#pragma optimize_for_size on
#include "include/oam_buffer.h"

/* fx32 -> the 8.8 fixed point the OAM affine slots hold. */
void OamBuffer_PackAffine(OamEntry *dest, const OamAffine *src)
{
    dest[0].affineParam = src->a >> 4;
    dest[1].affineParam = src->b >> 4;
    dest[2].affineParam = src->c >> 4;
    dest[3].affineParam = src->d >> 4;
}
