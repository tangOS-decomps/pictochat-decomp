#include "include/nitro/snd/snd.h"

void SND_FreeExChannel(SNDExChannel *chp)
{
    if (chp != NULL) {
        chp->callback = NULL;
        chp->callbackData = NULL;
    }
}
