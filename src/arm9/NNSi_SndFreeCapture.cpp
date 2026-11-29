//cpp
// decomp: module=unk_autoload_0 addr=0x0232e868 name=NNSi_SndFreeCapture
#pragma thumb on
#include "include/nns_snd.h"

extern "C" void NNSi_SndFreeCapture(u32 captureBitFlag)
{
    sSndResource.allocCapture &= ~captureBitFlag;
}
