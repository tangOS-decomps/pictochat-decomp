#include "include/nns_snd.h"

void NNS_SndUnlockChannel(u32 chBitFlag)
{
    if (chBitFlag == 0)
        return;

    SND_UnlockChannel(chBitFlag, 0);
    sSndResource.lockChannel &= ~chBitFlag;
}
