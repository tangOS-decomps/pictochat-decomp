// flags: -O4,p
#include "include/nns_sndheap.h"
#include "include/nitro/snd/snd.h"

NNSSndHeapHandle NNS_SndHeapCreate(void *startAddress, u32 size)
{
    u8 *end = (u8 *)startAddress + size;
    u8 *start = (u8 *)(((u32)startAddress + 3) & ~3);
    NNSSndHeap *heap;
    NNSiFndHeapHead *frmHeap;

    if (start > end)
        return NULL;
    if (end - start < sizeof(NNSSndHeap))
        return NULL;

    frmHeap = NNS_FndCreateFrmHeapEx(start + sizeof(NNSSndHeap), end - start - sizeof(NNSSndHeap), 0);
    if (frmHeap == NULL)
        return NULL;

    heap = (NNSSndHeap *)start;
    if (!NNSi_SndHeapInit(heap, frmHeap)) {
        NNS_FndDestroyFrmHeap(frmHeap);
        return NULL;
    }

    return heap;
}

void NNS_SndHeapDestroy(NNSSndHeapHandle heap)
{
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->handle);
}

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

void NNSi_SndHeapInitSection(NNSSndHeapSection *section)
{
    NNS_FndInitList(&section->blockList, offsetof(NNSSndHeapBlock, link));
}

BOOL NNSi_SndHeapInit(NNSSndHeap *heap, NNSiFndHeapHead *frmHeap)
{
    NNS_FndInitList(&heap->sectionList, offsetof(NNSSndHeapSection, link));
    heap->handle = frmHeap;

    if (!NNSi_SndHeapNewSection(heap))
        return FALSE;

    return TRUE;
}

BOOL NNSi_SndHeapNewSection(NNSSndHeap *heap)
{
    NNSSndHeapSection *section = NNS_FndAllocFromFrmHeapEx(heap->handle, sizeof(NNSSndHeapSection), 4);

    if (section == NULL)
        return FALSE;

    NNSi_SndHeapInitSection(section);
    NNS_FndAppendListObject(&heap->sectionList, section);
    return TRUE;
}

// Makes sure the ARM7 has finished with everything queued so far, so memory a
// dispose callback released is no longer in use.
void NNSi_SndHeapFlushCommand(void)
{
    u32 tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(tag);
}
