// decomp: module=unk_autoload_0 addr=0x0232f89c name=NNSi_SndHeapInit
#include "include/nns_sndheap.h"

BOOL NNSi_SndHeapInit(NNSSndHeap *heap, NNSiFndHeapHead *frmHeap)
{
    NNS_FndInitList(&heap->sectionList, offsetof(NNSSndHeapSection, link));
    heap->handle = frmHeap;

    if (!NNSi_SndHeapNewSection(heap))
        return FALSE;

    return TRUE;
}
