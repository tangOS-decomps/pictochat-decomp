// decomp: module=unk_autoload_0 addr=0x0232ece0 name=NNSi_SndInitPlayer
#include "include/nns_snd.h"

void NNSi_SndInitPlayer(NNSSndSeqPlayer *seqPlayer)
{
    seqPlayer->pauseFlag = 0;
    seqPlayer->activeFlag = 0;
    seqPlayer->startFlag = 0;
    seqPlayer->unk_34 = 0;
    seqPlayer->outVolume = 0;
    seqPlayer->volume = 127;
    seqPlayer->extVolume = 127;
    NNSi_SndFaderInit(&seqPlayer->fader);
    NNSi_SndFaderSet(&seqPlayer->fader, 127 << 8, 1);
}
