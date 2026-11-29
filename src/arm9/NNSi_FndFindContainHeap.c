// decomp: module=unk_autoload_0 addr=0x0232e198 name=NNSi_FndFindContainHeap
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
