//cpp
// decomp: module=unk_autoload_0 addr=0x0232ed94 name=NNSi_SndForceStopSeq
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNSi_SndForceStopSeq(NNSSndSeqPlayer *seqPlayer)
{
    // A fade-out was in progress: silence it before the hard stop.
    if (seqPlayer->status == NNS_SND_SEQ_PLAYER_STATUS_FADEOUT)
        SND_SetPlayerVolume(seqPlayer->playerNo, SND_VOLUME_DB_MIN);
    SND_StopSeq(seqPlayer->playerNo);
    NNSi_SndShutdownPlayer(seqPlayer);
}
