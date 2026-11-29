// decomp: module=unk_autoload_0 addr=0x0232ea30 name=NNSi_SndPlayerInit
#include "include/nns_snd.h"

void NNSi_SndPlayerInit(void)
{
    int i;

    NNS_FndInitList(&sPrioList, 0x14);
    NNS_FndInitList(&sFreeList, 0x14);
    for (i = 0; i < NNS_SND_SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &sSeqPlayer[i];

        seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FREE;
        seqPlayer->playerNo = i;
        NNS_FndAppendListObject(&sFreeList, seqPlayer);
    }

    for (i = 0; i < NNS_SND_PLAYER_NUM; i++) {
        NNSiSndPlayer *player = &sPlayer[i];

        NNS_FndInitList(&player->playerList, 0xc);
        NNS_FndInitList(&player->heapList, 0);
        player->volume = 127;
        player->playableSeqCount = 1;
        player->allocChBitFlag = 0;
    }
}
