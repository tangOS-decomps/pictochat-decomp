#include "include/nns_fnd.h"
#include "include/nns_sndheap.h"

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap)
{
    NNSi_FndFinalizeHeap(heap);
}
