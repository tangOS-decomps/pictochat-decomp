//cpp
// decomp: module=unk_autoload_0 addr=0x0232e250 name=NNSi_FndFinalizeHeap
#pragma thumb on
#include "include/nns_fnd.h"

extern "C" void NNSi_FndFinalizeHeap(NNSiFndHeapHead *heap)
{
    NNS_FndRemoveListObject(NNSi_FndFindListContainHeap(heap), heap);
}
