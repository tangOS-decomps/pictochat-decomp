#include "include/nns_snd.h"

BOOL NNS_SndLockChannel(u32 chBitFlag)
{
    if (chBitFlag == 0)
        return TRUE;
    if (chBitFlag & sSndResource.lockChannel)
        return FALSE;

    SND_LockChannel(chBitFlag, 0);
    sSndResource.lockChannel |= chBitFlag;
    return TRUE;
}
