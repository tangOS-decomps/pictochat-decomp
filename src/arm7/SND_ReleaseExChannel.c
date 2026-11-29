// decomp: module=arm7 addr=0x022c8280 name=SND_ReleaseExChannel
#include "include/nitro/snd/snd.h"

void SND_ReleaseExChannel(SNDExChannel *chp)
{
    chp->envStatus = SND_ENV_RELEASE;
}
