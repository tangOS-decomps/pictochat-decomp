#include "include/nitro/snd/snd.h"

void SND_SetExChannelSustain(SNDExChannel *chp, int sustain)
{
    chp->sustain = (u8)sustain;
}
