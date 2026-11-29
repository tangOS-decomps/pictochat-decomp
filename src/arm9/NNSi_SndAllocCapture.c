// decomp: module=unk_autoload_0 addr=0x0232e84c name=NNSi_SndAllocCapture
#pragma thumb on
#include "include/nns_snd.h"

BOOL NNSi_SndAllocCapture(u32 captureBitFlag)
{
    if (captureBitFlag & sSndResource.allocCapture)
        return FALSE;
    sSndResource.allocCapture |= captureBitFlag;
    return TRUE;
}
