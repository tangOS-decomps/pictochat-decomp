// decomp: module=unk_autoload_0 addr=0x0232e2b8 name=NNSi_FndInitMBlock
#include "include/nns_fnd.h"

NNSiFndExpHeapMBlockHead *NNSi_FndInitMBlock(const NNSiMemRegion *region, u16 signature)
{
    NNSiFndExpHeapMBlockHead *block = (NNSiFndExpHeapMBlockHead *)region->start;

    block->signature = signature;
    block->attribute = 0;
    block->blockSize = (u32)region->end - (u32)(block + 1);
    block->pMBHeadPrev = NULL;
    block->pMBHeadNext = NULL;
    return block;
}
