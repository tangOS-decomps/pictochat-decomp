#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetPlayableSeqCount(int playerNo, int seqCount)
{
    sPlayer[playerNo].playableSeqCount = (u16)seqCount;
}
