// decomp: module=unk_autoload_0 addr=0x0232e1f4 name=NNSi_FndInitHeapHead
#include "include/nns_fnd.h"

void NNSi_FndInitHeapHead(NNSiFndHeapHead *heap, u32 signature, void *heapStart, void *heapEnd, u16 optFlag)
{
    heap->signature = signature;
    heap->heapStart = heapStart;
    heap->heapEnd = heapEnd;
    heap->attribute = 0;
    // low 8 bits: the creation option flags
    heap->attribute &= ~0xff;
    heap->attribute |= optFlag & 0xff;

    NNS_FndInitList(&heap->childList, NNSI_HEAP_LINK_OFFSET);
    if (!sRootListInitialized) {
        NNS_FndInitList(&sRootList, NNSI_HEAP_LINK_OFFSET);
        sRootListInitialized = TRUE;
    }
    NNS_FndAppendListObject(NNSi_FndFindListContainHeap(heap), heap);
}
