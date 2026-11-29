// decomp: module=unk_autoload_0 addr=0x0232e614 name=NNSi_FndInitFrameHeap
#include "include/nns_fnd.h"

NNSiFndHeapHead *NNSi_FndInitFrameHeap(void *startAddress, void *endAddress, u16 optFlag)
{
    NNSiFndHeapHead *heap = (NNSiFndHeapHead *)startAddress;
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);

    NNSi_FndInitHeapHead(heap, NNSI_FRMHEAP_SIGNATURE, AddU32ToPtr(frmHeap, sizeof(NNSiFndFrmHeapHead)), endAddress,
                         optFlag);
    frmHeap->headAllocator = heap->heapStart;
    frmHeap->tailAllocator = heap->heapEnd;
    frmHeap->pState = NULL;
    return heap;
}
