//cpp
// decomp: module=unk_autoload_0 addr=0x0232e8c8 name=NNS_SndPlayerSetPlayableSeqCount
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount)
{
    sPlayer[playerNo].playableSeqCount = (u16)seqCount;
}
