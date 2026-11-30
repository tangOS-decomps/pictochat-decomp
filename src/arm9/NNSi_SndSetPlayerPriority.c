#include "include/nns_snd.h"

void NNSi_SndSetPlayerPriority(NNSSndSeqPlayer *seqPlayer, int prio)
{
    NNSiSndPlayer *player = seqPlayer->player;

    if (player != NULL) {
        NNS_FndRemoveListObject(&player->playerList, seqPlayer);
        seqPlayer->player = NULL;
    }
    NNS_FndRemoveListObject(&sPrioList, seqPlayer);

    seqPlayer->prio = prio;
    if (player != NULL)
        NNSi_SndInsertPlayerList(player, seqPlayer);
    NNSi_SndInsertPrioList(seqPlayer);
}
