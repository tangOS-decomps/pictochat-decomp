#pragma thumb on
#include "include/nns_snd.h"

int NNS_SndPlayerCountPlayingSeqByPlayerNo(int playerNo)
{
    return sPlayer[playerNo].playerList.numObjects;
}
