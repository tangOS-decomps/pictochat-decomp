#include "include/nns_sndheap.h"

void NNS_SndHeapDestroy(NNSSndHeapHandle heap)
{
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->handle);
}
