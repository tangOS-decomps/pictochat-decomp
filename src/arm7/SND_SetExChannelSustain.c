// decomp: module=arm7 addr=0x022c8268 name=SND_SetExChannelSustain
#include "include/nitro/snd/snd.h"

void SND_SetExChannelSustain(SNDExChannel *chp, int sustain)
{
    chp->sustain = (u8)sustain;
}
