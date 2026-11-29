// decomp: module=arm7 addr=0x022c8530 name=SND_InvalidateWave
// flags: -O4,s

// Stops every active PCM channel whose sample data lies in [start, end].

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

extern SNDExChannel G_0380583c[16];
extern void SND_StopChannel(int chNo, int flags);

void SND_InvalidateWave(const void *start, const void *end)
{
    unsigned char i;

    for (i = 0; i < 16; i++) {
        SNDExChannel *chp = &G_0380583c[i];
        if (chp->activeFlag && chp->type == 0 && start <= chp->data && chp->data <= end) {
            chp->startFlag = 0;
            SND_StopChannel(i, 0);
        }
    }
}
