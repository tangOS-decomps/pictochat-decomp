// decomp: module=unk_autoload_0 addr=0x0232e6cc name=NNSi_FndFrmFreeTail
#include "include/nns_fnd.h"

void NNSi_FndFrmFreeTail(NNSiFndHeapHead *heap)
{
    NNSiFndFrmHeapHead *frmHeap = GetFrmHeapHeadPtrFromHeapHead(heap);
    NNSiFndFrmHeapState *state;

    // Saved states must not bring back tail allocations freed here.
    for (state = frmHeap->pState; state != NULL; state = state->pPrevState)
        state->tailAllocator = heap->heapEnd;
    frmHeap->tailAllocator = heap->heapEnd;
}
