// decomp: module=unk_autoload_0 addr=0x0232e8ec name=NNS_SndPlayerCreateHeap
#include "include/nns_snd.h"

// Reserves size bytes of a sound heap for a player number's sequences.
BOOL NNS_SndPlayerCreateHeap(int playerNo, NNSSndHeapHandle heap, u32 size)
{
    NNSSndPlayerHeap *playerHeap;
    NNSSndHeapHandle sndHeap;
    void *buffer = NNS_SndHeapAlloc(heap, sizeof(NNSSndPlayerHeap) + size, NNSi_SndPlayerHeapDisposeCallback, 0, 0);

    if (buffer == NULL)
        return FALSE;

    playerHeap = (NNSSndPlayerHeap *)buffer;
    playerHeap->player = NULL;
    playerHeap->playerNo = playerNo;
    playerHeap->handle = NULL;
    sndHeap = NNS_SndHeapCreate(playerHeap + 1, size);
    if (sndHeap == NULL)
        return FALSE;
    playerHeap->handle = sndHeap;

    NNS_FndAppendListObject(&sPlayer[playerNo].heapList, playerHeap);
    return TRUE;
}
