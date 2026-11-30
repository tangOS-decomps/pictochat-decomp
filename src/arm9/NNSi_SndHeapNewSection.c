#include "include/nns_sndheap.h"

BOOL NNSi_SndHeapNewSection(NNSSndHeap *heap)
{
    NNSSndHeapSection *section = NNS_FndAllocFromFrmHeapEx(heap->handle, sizeof(NNSSndHeapSection), 4);

    if (section == NULL)
        return FALSE;

    NNSi_SndHeapInitSection(section);
    NNS_FndAppendListObject(&heap->sectionList, section);
    return TRUE;
}
