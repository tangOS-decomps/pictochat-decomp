// decomp: module=unk_autoload_0 addr=0x0232f8c0 name=NNSi_SndHeapNewSection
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
