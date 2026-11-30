#include "include/nns_snd.h"

void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer)
{
    NNSi_SndShutdownPlayer(seqPlayer);
}
