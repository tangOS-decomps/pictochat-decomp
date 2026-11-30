// flags: -O4,p
#include "include/nns_fnd.h"

void NNS_FndFreeToExpHeap(NNSiFndHeapHead *heap, void *memBlock)
{
    NNSiFndExpHeapHead *expHeap = GetExpHeapHeadPtrFromHeapHead(heap);
    NNSiFndExpHeapMBlockHead *block = GetMBlockHeadPtr(memBlock);
    NNSiMemRegion region;

    NNSi_FndGetRegionOfMBlock(&region, block);
    NNSi_FndRemoveMBlock(&expHeap->mbUsedList, block);
    NNSi_FndRecycleRegion(expHeap, &region);
}
