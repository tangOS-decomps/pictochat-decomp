// decomp: module=arm7 addr=0x022c83d0 name=SND_FreeExChannel
#include "include/nitro/snd/snd.h"

void SND_FreeExChannel(SNDExChannel *chp)
{
    if (chp != NULL) {
        chp->callback = NULL;
        chp->callbackData = NULL;
    }
}
