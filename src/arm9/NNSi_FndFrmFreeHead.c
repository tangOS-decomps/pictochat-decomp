// decomp: module=unk_autoload_0 addr=0x0232e6bc name=NNSi_FndFrmFreeHead
#include "include/nns_fnd.h"

void NNSi_FndFrmFreeHead(NNSiFndHeapHead *heap)
{
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    frmHeap->headAllocator = heap->heapStart;
    frmHeap->pState = NULL;
}
