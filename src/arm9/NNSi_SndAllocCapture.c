#pragma thumb on
#include "include/nns_snd.h"

BOOL NNSi_SndAllocCapture(u32 captureBitFlag)
{
    if (captureBitFlag & sSndResource.allocCapture)
        return FALSE;
    sSndResource.allocCapture |= captureBitFlag;
    return TRUE;
}
