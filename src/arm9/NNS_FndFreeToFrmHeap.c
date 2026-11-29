// decomp: module=unk_autoload_0 addr=0x0232e734 name=NNS_FndFreeToFrmHeap
#include "include/nns_fnd.h"

void NNS_FndFreeToFrmHeap(NNSiFndHeapHead *heap, int mode)
{
    if (mode & NNS_FND_FRMHEAP_FREE_HEAD)
        NNSi_FndFrmFreeHead(heap);
    if (mode & NNS_FND_FRMHEAP_FREE_TAIL)
        NNSi_FndFrmFreeTail(heap);
}
