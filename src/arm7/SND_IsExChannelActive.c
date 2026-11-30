#include "include/nitro/snd/snd.h"

BOOL SND_IsExChannelActive(SNDExChannel *chp)
{
    return chp->activeFlag;
}
