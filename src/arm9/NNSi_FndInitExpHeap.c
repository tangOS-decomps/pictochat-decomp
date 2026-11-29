// decomp: module=unk_autoload_0 addr=0x0232e2d4 name=NNSi_FndInitExpHeap
#include "include/nns_fnd.h"


NNSiFndHeapHead *NNSi_FndInitExpHeap(void *startAddress, void *endAddress, u16 optFlag)
{
    NNSiFndHeapHead *heap = (NNSiFndHeapHead *)startAddress;
    NNSiFndExpHeapHead *expHeap = (NNSiFndExpHeapHead *)(heap + 1);

    NNSi_FndInitHeapHead(heap, NNSI_EXPHEAP_SIGNATURE, expHeap + 1, endAddress, optFlag);
    expHeap->groupID = 0;
    expHeap->feature = 0;
    NNSi_FndSetBitValue(expHeap->feature, 0, 1, NNS_FND_EXPHEAP_ALLOC_MODE_FIRST);
    {
        NNSiFndExpHeapMBlockHead *block;
        NNSiMemRegion region;

        region.start = heap->heapStart;
        region.end = heap->heapEnd;
        block = NNSi_FndInitMBlock(&region, NNSI_EXPHEAP_FREE_SIGNATURE);
        expHeap->mbFreeList.head = block;
        expHeap->mbFreeList.tail = block;
        expHeap->mbUsedList.head = NULL;
        expHeap->mbUsedList.tail = NULL;
        return heap;
    }
}
