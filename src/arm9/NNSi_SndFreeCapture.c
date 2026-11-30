#pragma thumb on
#include "include/nns_snd.h"

void NNSi_SndFreeCapture(u32 captureBitFlag)
{
    sSndResource.allocCapture &= ~captureBitFlag;
}
