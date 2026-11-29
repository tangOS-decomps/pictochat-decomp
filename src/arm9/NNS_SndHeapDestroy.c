// decomp: module=unk_autoload_0 addr=0x0232f7cc name=NNS_SndHeapDestroy
#include "include/nns_sndheap.h"

void NNS_FndDestroyFrmHeap(NNSiFndHeapHead *heap);

void NNS_SndHeapDestroy(NNSSndHeapHandle heap)
{
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->handle);
}
