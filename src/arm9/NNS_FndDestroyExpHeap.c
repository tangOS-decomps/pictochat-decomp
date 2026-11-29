// decomp: module=unk_autoload_0 addr=0x0232e5c0 name=NNS_FndDestroyExpHeap
#include "include/nns_fnd.h"

void NNS_FndDestroyExpHeap(NNSiFndHeapHead *heap)
{
    NNSi_FndFinalizeHeap(heap);
}
