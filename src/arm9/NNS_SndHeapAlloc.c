// decomp: module=unk_autoload_0 addr=0x0232f84c name=NNS_SndHeapAlloc
#include "include/nns_sndheap.h"

void *NNS_SndHeapAlloc(NNSSndHeapHandle heap, u32 size, NNSSndHeapDisposeCallback callback,
                   u32 data1, u32 data2)
{
    NNSSndHeapSection *section;
    NNSSndHeapBlock *block;

    block = NNS_FndAllocFromFrmHeapEx(heap->handle, ((size + 0x1f) & ~0x1f) + sizeof(NNSSndHeapBlock), 32);
    if (block == NULL)
        return NULL;

    section = NNS_FndGetPrevListObject(&heap->sectionList, NULL);

    block->size = size;
    block->callback = callback;
    block->data1 = data1;
    block->data2 = data2;
    NNS_FndAppendListObject(&section->blockList, block);

    return block->buffer;
}
