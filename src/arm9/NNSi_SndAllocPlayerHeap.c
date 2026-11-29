// decomp: module=unk_autoload_0 addr=0x0232eca4 name=NNSi_SndAllocPlayerHeap
#include "include/nns_snd.h"

// Lends the first free heap of a player number to a sequence player.
NNSSndHeapHandle NNSi_SndAllocPlayerHeap(int playerNo, NNSSndSeqPlayer *seqPlayer)
{
    NNSSndPlayerHeap *heap = (NNSSndPlayerHeap *)NNS_FndGetNextListObject(&sPlayer[playerNo].heapList, NULL);

    if (heap == NULL)
        return NULL;
    NNS_FndRemoveListObject(&sPlayer[playerNo].heapList, heap);
    heap->player = seqPlayer;
    seqPlayer->heap = heap;
    NNS_SndHeapClear(heap->handle);
    return heap->handle;
}
