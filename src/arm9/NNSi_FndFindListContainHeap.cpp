//cpp
// decomp: module=unk_autoload_0 addr=0x0232e1d8 name=NNSi_FndFindListContainHeap
#pragma thumb on
#include "include/nns_fnd.h"

// The list a new heap inside memBlock belongs in.
extern "C" NNSFndList *NNSi_FndFindListContainHeap(const void *memBlock)
{
    NNSFndList *list = &sRootList;
    NNSiFndHeapHead *heap = NNSi_FndFindContainHeap(&sRootList, memBlock);

    if (heap != NULL)
        list = &heap->childList;
    return list;
}
