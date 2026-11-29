// decomp: module=unk_autoload_0 addr=0x0232ee64 name=NNSi_SndPlayerHeapDisposeCallback
#include "include/nns_snd.h"

// Sound heap callback for a player heap block being released.
void NNSi_SndPlayerHeapDisposeCallback(void *mem, u32 size, u32 data1, u32 data2)
{
    NNSSndPlayerHeap *heap = (NNSSndPlayerHeap *)mem;

    if (heap->handle == NULL)
        return;

    NNS_SndHeapDestroy(heap->handle);
    if (heap->player != NULL)
        heap->player->heap = NULL;
    else
        NNS_FndRemoveListObject(&sPlayer[heap->playerNo].heapList, heap);
}
