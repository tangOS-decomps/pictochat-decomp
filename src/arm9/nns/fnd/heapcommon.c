// flags: -O4,p
#include "include/nns_fnd.h"

NNSiFndHeapHead *NNSi_FndFindContainHeap(NNSFndList *list, const void *memBlock)
{
    NNSiFndHeapHead *heap = NULL;

    while ((heap = (NNSiFndHeapHead *)NNS_FndGetNextListObject(list, heap)) != NULL) {
        if ((u32)heap->heapStart <= (u32)memBlock && (u32)memBlock < (u32)heap->heapEnd) {
            NNSiFndHeapHead *child = NNSi_FndFindContainHeap(&heap->childList, memBlock);
            if (child != NULL)
                return child;
            return heap;
        }
    }
    return NULL;
}

#pragma push
#pragma thumb on

// The list a new heap inside memBlock belongs in.
NNSFndList *NNSi_FndFindListContainHeap(const void *memBlock)
{
    NNSFndList *list = &sRootList;
    NNSiFndHeapHead *heap = NNSi_FndFindContainHeap(&sRootList, memBlock);

    if (heap != NULL)
        list = &heap->childList;
    return list;
}
#pragma pop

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

#pragma push
#pragma thumb on

void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap)
{
    NNS_FndRemoveListObject(NNSi_FndFindListContainHeap(heap), heap);
}
#pragma pop
