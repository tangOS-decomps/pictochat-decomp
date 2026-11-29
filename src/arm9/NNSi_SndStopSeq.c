// decomp: module=unk_autoload_0 addr=0x0232ec6c name=NNSi_SndStopSeq
#include "include/nns_snd.h"

// Stops at once, or fades out over fadeFrame frames at the lowest priority.
void NNSi_SndStopSeq(NNSSndSeqPlayer *seqPlayer, int fadeFrame)
{
    if (seqPlayer == NULL)
        return;
    if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FREE)
        return;

    if (fadeFrame == 0) {
        NNSi_SndForceStopSeq(seqPlayer);
        return;
    }
    NNSi_SndFaderSet(&seqPlayer->fader, 0, fadeFrame);
    NNSi_SndSetPlayerPriority(seqPlayer, 0);
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_FADEOUT;
}
