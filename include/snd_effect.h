#ifndef SND_EFFECT_H
#define SND_EFFECT_H

// Live effect on the captured sound output: the capture callback runs one of
// a few processing functions over each captured block, with optional hooks
// before and after.

#include "include/nns_snd.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
    SND_EFFECT_NONE = 0,
    SND_EFFECT_TYPE_1 = 1,      // also turns on surround decay
    SND_EFFECT_TYPE_2 = 2,
    SND_EFFECT_TYPE_3 = 3
};

typedef struct SndEffect SndEffect;
typedef void (*SndEffectProcessFunc)(void *bufL, void *bufR, u32 len, SndEffect *effect);

struct SndEffect {
    int type;                           // 0x00
    SndEffectProcessFunc process;       // 0x04
    NNSSndCaptureCallback preHook;      // 0x08
    void *preHookArg;                   // 0x0c
    NNSSndCaptureCallback postHook;     // 0x10
    void *postHookArg;                  // 0x14
    u8 work[0xc0];                      // 0x18: state of the current process function
};

extern SndEffect G_02369d18;
#define sSndEffect G_02369d18

// Process functions and the capture callback (no symbol rows yet except 0x0233029c).
void SndEffect_OnCapture(void *bufL, void *bufR, u32 len, int format, void *arg);
void SndEffect_ProcessNone(void *bufL, void *bufR, u32 len, SndEffect *effect);
void SndEffect_ProcessSurround(void *bufL, void *bufR, u32 len, SndEffect *effect);
void FUN_023303cc(void *bufL, void *bufR, u32 len, SndEffect *effect);
void FUN_02330518(void *bufL, void *bufR, u32 len, SndEffect *effect);

void SND_SetSurroundDecay(int decay);                           // SND_SetSurroundDecay (command 22)
void MIi_CpuClear16(u32 value, void *dst, u32 size);      // MI_CpuFill-style clear
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);
void NNS_SndCaptureStopEffect(void);
BOOL NNS_SndCaptureStartEffect(void *buffer, u32 bufSize, int format, int sampleRate,
                               int numBlocks, NNSSndCaptureCallback callback, void *arg);

BOOL SndEffect_Start(void *buffer, u32 bufSize, int type);
void SndEffect_Stop(void);
void SndEffect_SetType(int type);

#ifdef __cplusplus
}
#endif

#endif // SND_EFFECT_H
