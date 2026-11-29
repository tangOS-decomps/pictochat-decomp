// decomp: module=arm7 addr=0x022c8288 name=SND_IsExChannelActive
#include "include/nitro/snd/snd.h"

BOOL SND_IsExChannelActive(SNDExChannel *chp)
{
    return chp->activeFlag;
}
