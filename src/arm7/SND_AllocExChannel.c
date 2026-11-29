// decomp: module=arm7 addr=0x022c8290 name=SND_AllocExChannel
// flags: -O4,s
#include "include/snd_exchannel_arm7.h"
#pragma thumb on

typedef struct SNDiChannelLocks {
    unsigned int weakLockChannel;
    unsigned int lockChannel;
} SNDiChannelLocks;

extern SNDiChannelLocks G_03805814;
extern const unsigned char G_038045e4[SND_CHANNEL_NUM];   /* channel allocation order */
extern const unsigned char G_038045e0[4];                 /* volume shift per divider */
extern SNDExChannel G_0380583c[SND_CHANNEL_NUM];

extern void SND_InitLfoParam(SNDLfo *lfo);

SNDExChannel *SND_AllocExChannel(unsigned int chBitMask, int prio, int strongRequest,
                           SNDExChannelCallback callback, void *callbackData)
{
    SNDExChannel *chp;
    int i;

    chBitMask &= ~G_03805814.lockChannel;
    if (!strongRequest) {
        chBitMask &= ~G_03805814.weakLockChannel;
    }

    chp = 0;
    for (i = 0; i < SND_CHANNEL_NUM; i++) {
        const int ch = G_038045e4[i];

        if (chBitMask & (1 << ch)) {
            SNDExChannel *const candidate = &G_0380583c[ch];

            if (chp == 0) {
                chp = candidate;
                continue;
            }
            if (candidate->prio > chp->prio) {
                continue;
            }
            if (candidate->prio == chp->prio) {
                /* Same priority: steal the quieter channel. */
                int volA = chp->volume & 0xff;
                int volB = candidate->volume & 0xff;
                int cmp;

                volA <<= 4;
                volB <<= 4;

                volA >>= G_038045e0[chp->volume >> 8];
                volB >>= G_038045e0[candidate->volume >> 8];
                if (volA != volB) {
                    cmp = volA < volB ? 1 : -1;
                } else {
                    cmp = 0;
                }
                if (cmp >= 0) {
                    continue;
                }
            }
            chp = candidate;
        }
    }

    if (chp == 0) {
        return 0;
    }
    if (prio < chp->prio) {
        return 0;
    }

    if (chp->callback != 0) {
        chp->callback(chp, SND_EX_CHANNEL_CALLBACK_DROP, chp->callbackData);
    }
    chp->syncFlag = SND_EX_CHANNEL_SYNC_STOP;
    chp->activeFlag = 0;

    chp->nextLink = 0;
    chp->callback = callback;
    chp->callbackData = callbackData;
    chp->length = 0;
    chp->prio = (unsigned char)prio;
    chp->volume = 127;
    chp->startFlag = 0;
    chp->autoSweep = 1;
    chp->key = SND_DEFAULT_KEY;
    chp->originalKey = SND_DEFAULT_KEY;
    chp->velocity = 127;
    chp->initPan = 0;
    chp->userDecay = 0;
    chp->userDecay2 = 0;
    chp->userPitch = 0;
    chp->userPan = 0;
    chp->panRange = 127;
    chp->sweepPitch = 0;
    chp->sweepLength = 0;
    chp->sweepCounter = 0;
    chp->attack = 0;
    chp->decay = 0xffff;
    chp->sustain = 127;
    chp->release = 0xffff;
    SND_InitLfoParam(&chp->lfo);
    return chp;
}
