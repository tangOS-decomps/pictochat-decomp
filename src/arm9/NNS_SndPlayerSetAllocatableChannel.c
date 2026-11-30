#pragma thumb on
#include "include/nns_snd.h"

void NNS_SndPlayerSetAllocatableChannel(int playerNo, u32 chBitFlag)
{
    sPlayer[playerNo].allocChBitFlag = chBitFlag;
}
