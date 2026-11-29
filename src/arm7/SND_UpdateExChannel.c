// decomp: module=arm7 addr=0x022c7d38 name=SND_UpdateExChannel
// flags: -O4,s

// Pushes each extended channel's pending changes (stop, start, timer, volume, pan)
// to the hardware, then starts every channel flagged to start in one go.

#pragma thumb on

#include "include/snd_exchannel_arm7.h"

extern SNDExChannel G_0380583c[16];
extern void SND_StopChannel(int chNo, int flags);
extern void SND_SetupChannelPcm(int chNo, const void *dataAddr, int format, int loop, int loopStart,
                                int loopLen, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelPsg(int chNo, int duty, int volume, int shift, int timer, int pan);
extern void SND_SetupChannelNoise(int chNo, int volume, int shift, int timer, int pan);
extern void SND_SetChannelTimer(int chNo, int timer);
extern void SND_SetChannelVolume(int chNo, int volume, int shift);
extern void SND_SetChannelPan(int chNo, int pan);

#define REG_SOUNDxCNT_E(ch)   (*(volatile unsigned char *)(((ch) << 4) + 0x04000403))

void SND_UpdateExChannel(void)
{
    SNDExChannel *chp;
    int ch;

    for (ch = 0; ch < 16; ch++) {
        chp = &G_0380583c[ch];

        if (chp->syncFlag == 0)
            continue;
        if (chp->syncFlag & 2)
            SND_StopChannel(ch, 0);
        if (chp->syncFlag & 1) {
            switch (chp->type) {
            case 0:
                SND_SetupChannelPcm(ch, chp->data, chp->wave.format, chp->wave.loopEnable ? 1 : 2,
                                    chp->wave.loopStart, (int)chp->wave.loopLen, chp->volume & 0xff,
                                    chp->volume >> 8, chp->timer, chp->pan);
                break;
            case 1:
                SND_SetupChannelPsg(ch, (int)chp->data, chp->volume & 0xff, chp->volume >> 8,
                                    chp->timer, chp->pan);
                break;
            case 2:
                SND_SetupChannelNoise(ch, chp->volume & 0xff, chp->volume >> 8, chp->timer, chp->pan);
                break;
            }
        } else {
            if (chp->syncFlag & 4)
                SND_SetChannelTimer(ch, chp->timer);
            if (chp->syncFlag & 8)
                SND_SetChannelVolume(ch, chp->volume & 0xff, chp->volume >> 8);
            if (chp->syncFlag & 0x10)
                SND_SetChannelPan(ch, chp->pan);
        }
    }
    for (ch = 0; ch < 16; ch++) {
        chp = &G_0380583c[ch];

        if (chp->syncFlag) {
            if (chp->syncFlag & 1)
                REG_SOUNDxCNT_E(ch) |= 0x80;
            chp->syncFlag = 0;
        }
    }
}
