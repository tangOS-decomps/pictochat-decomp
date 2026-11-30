#include "include/nns_fnd.h"

void NNSi_FndFrmFreeHead(NNSiFndHeapHead *heap)
{
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    frmHeap->headAllocator = heap->heapStart;
    frmHeap->pState = NULL;
}
