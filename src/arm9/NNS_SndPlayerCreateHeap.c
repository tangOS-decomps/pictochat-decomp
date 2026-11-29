// decomp: module=unk_autoload_0 addr=0x0232e8ec name=NNS_SndPlayerCreateHeap
#include "include/nns_snd.h"

void *FUN_0232f84c(void *heap, u32 size, void (*callback)(void *, u32, u32, u32), u32 data1, u32 data2);
void *FUN_0232f780(void *buffer, u32 size);

// Reserves size bytes of a sound heap for a player number's sequences.
BOOL NNS_SndPlayerCreateHeap(int playerNo, void *heap, u32 size)
{
    NNSSndPlayerHeap *playerHeap;
    void *frameHeap;
    void *buffer = FUN_0232f84c(heap, sizeof(NNSSndPlayerHeap) + size, NNSi_SndPlayerHeapDisposeCallback, 0, 0);

    if (buffer == NULL)
        return FALSE;

    playerHeap = (NNSSndPlayerHeap *)buffer;
    playerHeap->player = NULL;
    playerHeap->playerNo = playerNo;
    playerHeap->handle = NULL;
    frameHeap = FUN_0232f780(playerHeap + 1, size);
    if (frameHeap == NULL)
        return FALSE;
    playerHeap->handle = frameHeap;

    NNS_FndAppendListObject(&sPlayer[playerNo].heapList, playerHeap);
    return TRUE;
}
