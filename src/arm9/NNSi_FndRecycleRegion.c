// decomp: module=unk_autoload_0 addr=0x0232e514 name=NNSi_FndRecycleRegion
#include "include/nns_fnd.h"

// Returns a freed region to the free list, merging it with the free blocks
// directly before and after it.
BOOL NNSi_FndRecycleRegion(NNSiFndExpHeapHead *expHeap, const NNSiMemRegion *region)
{
    NNSiFndExpHeapMBlockHead *prevFree = NULL;
    NNSiMemRegion freeRgn = *region;

    {
        NNSiFndExpHeapMBlockHead *block;

        for (block = expHeap->mbFreeList.head; block != NULL; block = block->pMBHeadNext) {
            if ((void *)block < region->start) {
                prevFree = block;
                continue;
            }
            if ((void *)block == region->end) {
                freeRgn.end = GetMBlockEndAddr(block);
                NNSi_FndRemoveMBlock(&expHeap->mbFreeList, block);
            }
            break;
        }
    }

    if (prevFree != NULL && GetMBlockEndAddr(prevFree) == region->start) {
        freeRgn.start = prevFree;
        prevFree = NNSi_FndRemoveMBlock(&expHeap->mbFreeList, prevFree);
    }

    if (GetOffsetFromPtr(freeRgn.start, freeRgn.end) < sizeof(NNSiFndExpHeapMBlockHead))
        return FALSE;

    NNSi_FndInsertMBlock(&expHeap->mbFreeList, NNSi_FndInitMBlock(&freeRgn, NNSI_EXPHEAP_FREE_SIGNATURE), prevFree);
    return TRUE;
}
