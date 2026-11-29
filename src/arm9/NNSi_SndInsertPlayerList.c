// decomp: module=unk_autoload_0 addr=0x0232ed20 name=NNSi_SndInsertPlayerList
#include "include/nns_snd.h"

// Keeps the player list sorted by priority, lowest first.
void NNSi_SndInsertPlayerList(NNSiSndPlayer *player, NNSSndSeqPlayer *seqPlayer)
{
    NNSSndSeqPlayer *next = NULL;

    while ((next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&player->playerList, next)) != NULL) {
        if (seqPlayer->prio < next->prio)
            break;
    }
    NNS_FndInsertListObject(&player->playerList, next, seqPlayer);
    seqPlayer->player = player;
}
