#include "include/nns_snd.h"

void NNS_SndPlayerStopSeqAll(int fadeFrame)
{
    int i;

    for (i = 0; i < NNS_SND_SEQ_PLAYER_NUM; i++) {
        NNSSndSeqPlayer *seqPlayer = &sSeqPlayer[i];

        if (seqPlayer->status != NNS_SND_SEQ_PLAYER_STATUS_FREE)
            NNSi_SndStopSeq(seqPlayer, fadeFrame);
    }
}
