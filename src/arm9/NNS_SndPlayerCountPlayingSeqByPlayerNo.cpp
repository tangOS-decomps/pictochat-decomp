//cpp
// decomp: module=unk_autoload_0 addr=0x0232e998 name=NNS_SndPlayerCountPlayingSeqByPlayerNo
#pragma thumb on
#include "include/nns_snd.h"

extern "C" int NNS_SndPlayerCountPlayingSeqByPlayerNo(int playerNo)
{
    return sPlayer[playerNo].playerList.numObjects;
}
