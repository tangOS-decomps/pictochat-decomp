#include "include/nns_sndheap.h"

BOOL NNSi_SndHeapInit(NNSSndHeap *heap, NNSiFndHeapHead *frmHeap)
{
    NNS_FndInitList(&heap->sectionList, offsetof(NNSSndHeapSection, link));
    heap->handle = frmHeap;

    if (!NNSi_SndHeapNewSection(heap))
        return FALSE;

    return TRUE;
}
