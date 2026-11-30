#pragma thumb on
#include "include/nns_fnd.h"

void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap)
{
    NNS_FndRemoveListObject(NNSi_FndFindListContainHeap(heap), heap);
}
