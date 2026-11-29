// decomp: module=unk_autoload_0 addr=0x0232ee10 name=NNSi_SndShutdownPlayer
#include "include/nns_snd.h"

// Detaches a stopped sequence player from its handle, player number and heap
// and returns it to the free list.
void NNSi_SndShutdownPlayer(NNSSndSeqPlayer *seqPlayer)
{
    NNSiSndPlayer *player;

    if (seqPlayer->handle != NULL) {
        seqPlayer->handle->player = NULL;
        seqPlayer->handle = NULL;
    }

    player = seqPlayer->player;
    NNS_FndRemoveListObject(&player->playerList, seqPlayer);
    seqPlayer->player = NULL;

    if (seqPlayer->heap != NULL) {
        NNS_FndAppendListObject(&player->heapList, seqPlayer->heap);
        seqPlayer->heap->player = NULL;
        seqPlayer->heap = NULL;
    }

    NNS_FndRemoveListObject(&sPrioList, seqPlayer);
    NNS_FndAppendListObject(&sFreeList, seqPlayer);
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FREE;
}
