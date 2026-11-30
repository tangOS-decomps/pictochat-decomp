// flags: -O4,p
#include "include/snd_effect.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/interrupt.h"
#include "include/nitro/os/cache.h"

BOOL SndEffect_Start(void *buffer, u32 bufSize, int type)
{
    SndEffect_SetType(type);
    return NNS_SndCaptureStartEffect(buffer, bufSize, NNS_SND_CAPTURE_FORMAT_PCM16, 32000, 2,
                                     SndEffect_OnCapture, &sSndEffect);
}

void SndEffect_Stop(void)
{
    if (sSndEffect.type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(0);

    NNS_SndCaptureStopEffect();
}

#define SURROUND_DECAY 0x3000

void SndEffect_SetType(int type)
{
    u32 enabled;

    if (type == sSndEffect.type)
        return;

    if (sSndEffect.type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(0);

    enabled = OS_DisableInterrupts();
    MIi_CpuClear16(0, sSndEffect.work, sizeof(sSndEffect.work));
    sSndEffect.type = type;

    switch (type) {
    case SND_EFFECT_TYPE_1:
        sSndEffect.process = SndEffect_ProcessSurround;
        break;
    case SND_EFFECT_TYPE_2:
        sSndEffect.process = FUN_023303cc;
        break;
    case SND_EFFECT_TYPE_3:
        sSndEffect.process = FUN_02330518;
        break;
    case SND_EFFECT_NONE:
        sSndEffect.process = SndEffect_ProcessNone;
        break;
    default:
        sSndEffect.process = SndEffect_ProcessNone;
        break;
    }

    OS_RestoreInterrupts(enabled);

    if (type == SND_EFFECT_TYPE_1)
        SND_SetSurroundDecay(SURROUND_DECAY);
}

// Capture callback: run the hooks and the effect over the block, then write
// it back so the ARM7 plays the processed sound.
void SndEffect_OnCapture(void *bufL, void *bufR, u32 len, int format, void *arg)
{
    SndEffect *effect = (SndEffect *)arg;

    if (effect->preHook != NULL)
        effect->preHook(bufL, bufR, len, format, effect->preHookArg);
    effect->process(bufL, bufR, len, effect);
    if (effect->postHook != NULL)
        effect->postHook(bufL, bufR, len, format, effect->postHookArg);

    DC_FlushRange(bufL, len);
    DC_FlushRange(bufR, len);
}

void SndEffect_ProcessNone(void *bufL, void *bufR, u32 len, SndEffect *effect)
{
}

#define SAMPLE_MIN (-0x8000)
#define SAMPLE_MAX 0x7fff
#define SURROUND_DELAY 2

// Work area: the side signal (L - R) of the last samples of the previous
// block, added back into the first samples of this one.
typedef struct SurroundEffect {
    u8 header[0x18];                    // SndEffect up to its work area
    s32 delayed[SURROUND_DELAY];
} SurroundEffect;

#define SURROUND_WORK(effect) ((SurroundEffect *)(effect))

// Widen the stereo image: each sample gets the side signal from two samples
// earlier, added to the left and taken from the right.
void SndEffect_ProcessSurround(void *bufL, void *bufR, u32 len, SndEffect *effect)
{
    s16 *left = (s16 *)bufL;
    s16 *right = (s16 *)bufR;
    u32 count = len >> 1;
    s16 next[SURROUND_DELAY];
    s16 *l;
    s16 *r;
    s32 side;
    s32 sample;
    int i;

    for (i = 0; i < SURROUND_DELAY; i++) {
        side = left[count - SURROUND_DELAY + i] - right[count - SURROUND_DELAY + i];
        if (side < SAMPLE_MIN)
            side = SAMPLE_MIN;
        else if (side > SAMPLE_MAX)
            side = SAMPLE_MAX;
        next[i] = side;
    }

    // Walk backwards so the delayed samples are still unmodified.
    for (l = &left[count - 1], r = &right[count - 1]; l >= left + SURROUND_DELAY; l--, r--) {
        s32 newL, newR;
        side = l[-SURROUND_DELAY] - r[-SURROUND_DELAY];
        newL = *l + side;
        newR = *r - side;
        if (side >= 0) {
            if (newL < SAMPLE_MAX)
                *l = newL;
            else
                *l = SAMPLE_MAX;
            if (newR > SAMPLE_MIN)
                *r = newR;
            else
                *r = SAMPLE_MIN;
        } else {
            if (newL > SAMPLE_MIN)
                *l = newL;
            else
                *l = SAMPLE_MIN;
            if (newR < SAMPLE_MAX)
                *r = newR;
            else
                *r = SAMPLE_MAX;
        }
    }

    for (i = SURROUND_DELAY - 1; i >= 0; i--) {
        sample = left[i] + SURROUND_WORK(effect)->delayed[i];
        if (sample < SAMPLE_MIN)
            sample = SAMPLE_MIN;
        else if (sample > SAMPLE_MAX)
            sample = SAMPLE_MAX;
        left[i] = sample;
        sample = right[i] - SURROUND_WORK(effect)->delayed[i];
        if (sample < SAMPLE_MIN)
            sample = SAMPLE_MIN;
        else if (sample > SAMPLE_MAX)
            sample = SAMPLE_MAX;
        right[i] = sample;
    }

    for (i = 0; i < SURROUND_DELAY; i++)
        SURROUND_WORK(effect)->delayed[i] = next[i];
}
