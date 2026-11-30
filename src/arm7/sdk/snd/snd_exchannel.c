// flags: -O4,s
#include "include/snd_exchannel_arm7.h"
#include "include/nitro/snd/snd.h"

#pragma push
#pragma thumb on

void SND_ExChannelInit(void)
{
    int i;

    for (i = 0; i < SND_CHANNEL_NUM; i++) {
        SNDExChannel *chp = &SNDi_Work.channel[i];
        chp->myNo = (u8)i;
        chp->syncFlag = 0;
        chp->activeFlag = 0;
    }
    G_03805814.lockChannel = 0;
    G_03805814.weakLockChannel = 0;
}
#pragma pop

#pragma push
// Pushes each extended channel's pending changes (stop, start, timer, volume, pan)
// to the hardware, then starts every channel flagged to start in one go.

#pragma thumb on

#define REG_SOUNDxCNT_E(ch)   (*(volatile unsigned char *)(((ch) << 4) + 0x04000403))

void SND_UpdateExChannel(void)
{
    SNDExChannel *chp;
    int ch;

    for (ch = 0; ch < 16; ch++) {
        chp = &SNDi_Work.channel[ch];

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
        chp = &SNDi_Work.channel[ch];

        if (chp->syncFlag) {
            if (chp->syncFlag & 1)
                REG_SOUNDxCNT_E(ch) |= 0x80;
            chp->syncFlag = 0;
        }
    }
}
#pragma pop

#pragma push
#pragma thumb on

BOOL SND_StartExChannelPcm(SNDExChannel *chp, const SNDWaveParam *wave, const void *data,
                           s32 length)
{
    chp->type = SND_EX_CHANNEL_PCM;
    chp->wave = *wave;
    chp->data = data;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
#pragma pop

#pragma push
// Only channels 8..13 can play PSG square waves; the duty rides in the data
// pointer and the timer starts at the PSG base rate.

#pragma thumb on

BOOL SND_StartExChannelPsg(SNDExChannel *chp, int duty, s32 length)
{
    if (chp->myNo < 8) return FALSE;
    if (chp->myNo > 13) return FALSE;
    chp->type = SND_EX_CHANNEL_PSG;
    chp->data = (const void *)duty;
    chp->wave.timer = 8006;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
#pragma pop

#pragma push
// Same shape as SND_StartExChannelPsg for the two noise channels, 14 and 15.

#pragma thumb on

BOOL SND_StartExChannelNoise(SNDExChannel *chp, s32 length)
{
    if (chp->myNo < 14) return FALSE;
    if (chp->myNo > 15) return FALSE;
    chp->type = SND_EX_CHANNEL_NOISE;
    chp->wave.timer = 8006;
    SndEx_StartChannel(chp, length);
    return TRUE;
}
#pragma pop

#pragma push
// Steps the attack/decay/sustain/release envelope on a periodic tick and returns
// the current envelope level.

#pragma thumb on

extern const short G_038043e0[128];

int SND_UpdateExChannelEnvelope(SNDExChannel *chp, int doPeriodicProc)
{
    if (doPeriodicProc) {
        switch (chp->envStatus) {
        case 0:
            chp->envDecay = -((-chp->envDecay * chp->attack) >> 8);
            if (chp->envDecay == 0)
                chp->envStatus = 1;
            break;
        case 1: {
            int sustain = G_038043e0[chp->sustain] << 7;
            chp->envDecay -= chp->decay;
            if (chp->envDecay <= sustain) {
                chp->envDecay = sustain;
                chp->envStatus = 2;
            }
            break;
        }
        case 2:
            break;
        case 3:
            chp->envDecay -= chp->release;
            break;
        }
    }
    return chp->envDecay >> 7;
}
#pragma pop

#pragma push
// Stores a remapped attack rate: below 0x6d the value is complemented
// directly, at or above it the value comes from the lookup table at G_038045f4
// indexed from the top.

#pragma thumb on
extern const u8 G_038045f4[];          // attack table for the top of the range
void SND_SetExChannelAttack(SNDExChannel *chp, int attack)
{
    u8 v;
    if (attack < 0x6d) v = (u8)(0xff - attack);
    else v = G_038045f4[0x7f - attack];
    chp->attack = v;
}
#pragma pop

void SND_SetExChannelDecay(SNDExChannel *chp, int decay)
{
    chp->decay = SndEx_CalcDecayCoeff(decay);
}

void SND_SetExChannelSustain(SNDExChannel *chp, int sustain)
{
    chp->sustain = (u8)sustain;
}

#pragma push
#pragma thumb on

void SND_SetExChannelRelease(SNDExChannel *chp, int release)
{
    chp->release = SndEx_CalcDecayCoeff(release);
}
#pragma pop

void SND_ReleaseExChannel(SNDExChannel *chp)
{
    chp->envStatus = SND_ENV_RELEASE;
}

BOOL SND_IsExChannelActive(SNDExChannel *chp)
{
    return chp->activeFlag;
}

#pragma push
#pragma thumb on

extern const unsigned char G_038045e4[SND_CHANNEL_NUM];   /* channel allocation order */
extern const unsigned char G_038045e0[4];                 /* volume shift per divider */

SNDExChannel *SND_AllocExChannel(u32 chBitMask, int prio, BOOL strongRequest,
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
            SNDExChannel *const candidate = &SNDi_Work.channel[ch];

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
    SND_InitLfoParam(&chp->lfo.param);
    return chp;
}
#pragma pop

void SND_FreeExChannel(SNDExChannel *chp)
{
    if (chp != NULL) {
        chp->callback = NULL;
        chp->callbackData = NULL;
    }
}

#pragma push
// THUMB (the nominal size 0x70 is a multiple of 4, but this really is Thumb).
// NOTE: verify with --size 0x78, not the nominal 0x70 - the stated size
// excludes this function's own trailing 2-word literal pool.

#pragma thumb on

// Stops and frees every channel in chBitMask that is not hard-locked, telling
// its owner through the callback first. The ROM clears syncFlag and
// activeFlag as two separate read-modify-writes.
void SND_StopUnlockedChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *chp;
    int i;

    for (i = 0; i < SND_CHANNEL_NUM && chBitMask != 0; i++, chBitMask >>= 1) {
        if (chBitMask & 1) {
            chp = &SNDi_Work.channel[i];

            if (!(G_03805814.lockChannel & (1u << i))) {
                if (chp->callback != NULL) {
                    chp->callback(chp, SND_EX_CHANNEL_CALLBACK_DROP, chp->callbackData);
                }
                SND_StopChannel(i, 0);
                chp->prio = 0;
                SND_FreeExChannel(chp);
                chp->syncFlag = 0;
                chp->activeFlag = 0;
            }
        }
    }
}
#pragma pop

#pragma push
//
// Takes every channel in chBitMask away from the sequencer: each one not
// already locked is dropped (its callback told so), stopped and freed. Then
// the mask joins the weak lock set (flags bit 0) or the hard lock set.
//
// NOTE: verify with --size 0xa0, not 0x96 - the stated bound stops inside
// this function's own alignment padding + trailing pool.

#pragma thumb on

void SND_LockChannel(u32 chBitMask, u32 flags)
{
    SNDExChannel *chp;
    int i;
    u32 m;

    m = chBitMask;
    i = 0;
    while (i < SND_CHANNEL_NUM && m != 0) {
        if (m & 1) {
            chp = &SNDi_Work.channel[i];
            if (!(G_03805814.lockChannel & (1UL << i))) {
                if (chp->callback != NULL) {
                    chp->callback(chp, SND_EX_CHANNEL_CALLBACK_DROP, chp->callbackData);
                }
                SND_StopChannel(i, 0);
                chp->prio = 0;
                SND_FreeExChannel(chp);
                chp->syncFlag = 0;
                chp->activeFlag = 0;
            }
        }
        i++;
        m >>= 1;
    }

    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL) {
        G_03805814.weakLockChannel |= chBitMask;
    } else {
        G_03805814.lockChannel |= chBitMask;
    }
}
#pragma pop

#pragma push
#pragma thumb on

void SND_UnlockChannel(u32 chBitMask, u32 flags)
{
    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
        G_03805814.weakLockChannel &= ~chBitMask;
    else
        G_03805814.lockChannel &= ~chBitMask;
}
#pragma pop

#pragma push
#pragma thumb on

u32 SND_GetLockedChannel(u32 flags)
{
    if (flags & SND_LOCK_IMPLIED_ALLOC_CHANNEL)
        return G_03805814.weakLockChannel;
    return G_03805814.lockChannel;
}
#pragma pop

#pragma push
// Stops every active PCM channel whose sample data lies in [start, end].

#pragma thumb on

void SND_InvalidateWave(const void *start, const void *end)
{
    unsigned char i;

    for (i = 0; i < 16; i++) {
        SNDExChannel *chp = &SNDi_Work.channel[i];
        if (chp->activeFlag && chp->type == 0 && start <= chp->data && chp->data <= end) {
            chp->startFlag = 0;
            SND_StopChannel(i, 0);
        }
    }
}
#pragma pop

void SND_InitLfoParam(SNDLfoParam *param)
{
    param->target = 0;
    param->depth = 0;
    param->range = 1;
    param->speed = 16;
    param->delay = 0;
}

#pragma push
// Counts down the LFO delay, then advances the phase by speed << 6 (high byte
// wraps at 128 sine steps, low byte keeps the fraction).

#pragma thumb on

void SND_UpdateLfo(SNDLfo *lfo)
{
    if (lfo->delayCounter < lfo->param.delay) {
        lfo->delayCounter++;
    } else {
        unsigned int tmp = lfo->counter;
        tmp += lfo->param.speed << 6;
        tmp >>= 8;
        while (tmp >= 0x80)
            tmp -= 0x80;
        lfo->counter += lfo->param.speed << 6;
        lfo->counter &= 0xff;
        lfo->counter |= tmp << 8;
    }
}
#pragma pop

#pragma push
#pragma thumb on

int SND_GetLfoValue(SNDLfo *lfo)
{
    if (lfo->param.depth == 0)
        return 0;
    if (lfo->delayCounter < lfo->param.delay)
        return 0;
    return SND_SinIdx((unsigned int)lfo->counter >> 8) * lfo->param.depth * lfo->param.range;
}
#pragma pop
