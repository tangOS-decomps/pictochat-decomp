//cpp
// decomp: module=unk_autoload_0 addr=0x0232e260 name=NNSi_FndGetRegionOfMBlock
#pragma thumb on
#include "include/nns_fnd.h"

// The whole span a block occupies: its alignment padding, header and body.
extern "C" void NNSi_FndGetRegionOfMBlock(NNSiMemRegion *region, NNSiFndExpHeapMBlockHead *block)
{
    u16 alignment = NNSi_FndGetBitValue(block->attribute, 8, 7);

    region->start = (u8 *)block - alignment;
    region->end = (void *)(block->blockSize + (u32)(block + 1));
}
