//cpp
// decomp: module=unk_autoload_0 addr=0x0232e8dc name=NNS_SndPlayerSetAllocatableChannel
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag)
{
    sPlayer[playerNo].allocChBitFlag = chBitFlag;
}
