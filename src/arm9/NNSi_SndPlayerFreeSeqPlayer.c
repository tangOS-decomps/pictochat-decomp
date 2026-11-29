// decomp: module=unk_autoload_0 addr=0x0232ec24 name=NNSi_SndPlayerFreeSeqPlayer
#include "include/nns_snd.h"

void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer)
{
    NNSi_SndShutdownPlayer(seqPlayer);
}
