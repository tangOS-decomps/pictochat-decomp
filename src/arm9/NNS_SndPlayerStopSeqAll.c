// decomp: module=unk_autoload_0 addr=0x0232e958 name=NNS_SndPlayerStopSeqAll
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
