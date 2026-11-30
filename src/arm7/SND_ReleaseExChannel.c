#include "include/nitro/snd/snd.h"

void SND_ReleaseExChannel(SNDExChannel *chp)
{
    chp->envStatus = SND_ENV_RELEASE;
}
