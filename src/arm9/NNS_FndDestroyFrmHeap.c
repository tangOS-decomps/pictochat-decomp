// decomp: module=unk_autoload_0 addr=0x0232e708 name=NNS_FndDestroyFrmHeap
#include "include/nns_fnd.h"
#include "include/nns_sndheap.h"

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap)
{
    NNSi_FndFinalizeHeap(heap);
}
