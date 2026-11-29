// decomp: module=unk_autoload_0 addr=0x0232f7dc name=NNS_SndHeapClear
#include "include/nns_sndheap.h"

void NNS_SndHeapClear(NNSSndHeapHandle heap)
{
    NNSSndHeapSection *section;
    NNSSndHeapBlock *block;
    BOOL doCallback = FALSE;

    while ((section = NNS_FndGetPrevListObject(&heap->sectionList, NULL)) != NULL) {
        block = NNS_FndGetPrevListObject(&section->blockList, NULL);
        while (block != NULL) {
            if (block->callback != NULL) {
                block->callback(block->buffer, block->size, block->data1, block->data2);
                doCallback = TRUE;
            }
            block = NNS_FndGetPrevListObject(&section->blockList, block);
        }
        NNS_FndRemoveListObject(&heap->sectionList, section);
    }

    NNS_FndFreeToFrmHeap(heap->handle, NNS_FND_FRMHEAP_FREE_ALL);

    if (doCallback)
        NNSi_SndHeapFlushCommand();

    NNSi_SndHeapNewSection(heap);
}
