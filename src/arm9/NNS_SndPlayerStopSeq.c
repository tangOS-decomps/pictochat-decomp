// decomp: module=unk_autoload_0 addr=0x0232ec6c name=NNS_SndPlayerStopSeq
#include "include/nns_snd.h"

// Stops at once, or fades out over fadeFrame frames at the lowest priority.
void NNS_SndPlayerStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame)
{
    if (seqPlayer == NULL)
        return;
    if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FREE)
        return;

    if (fadeFrame == 0) {
        NNSi_SndForceStopSeq(seqPlayer);
        return;
    }
    FUN_02330590(&seqPlayer->fader, 0, fadeFrame);
    NNSi_SndSetPlayerPriority(seqPlayer, 0);
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FADEOUT;
}
