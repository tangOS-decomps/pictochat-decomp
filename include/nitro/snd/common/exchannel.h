#ifndef NITRO_SND_COMMON_EXCHANNEL_H
#define NITRO_SND_COMMON_EXCHANNEL_H

// NitroSDK snd/common/lfo.h and exchannel.h: the ARM7 sound driver's extended
// channels, each a hardware channel plus its envelope, LFO and sweep state.

#include "include/nds/types.h"
#include "include/nitro/snd/common/bank.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_CHANNEL_NUM                 16
#define SND_DEFAULT_KEY                 60

enum {
    SND_EX_CHANNEL_PCM = 0,
    SND_EX_CHANNEL_PSG = 1,
    SND_EX_CHANNEL_NOISE = 2
};

enum {
    SND_ENV_ATTACK = 0,
    SND_ENV_DECAY = 1,
    SND_ENV_SUSTAIN = 2,
    SND_ENV_RELEASE = 3
};

#define SND_EX_CHANNEL_CALLBACK_DROP    0
#define SND_EX_CHANNEL_CALLBACK_FINISH  1
#define SND_EX_CHANNEL_SYNC_START       1
#define SND_EX_CHANNEL_SYNC_STOP        2

typedef struct SNDLfoParam {
    u8 target;                  // 0x00
    u8 speed;                   // 0x01
    u8 depth;                   // 0x02
    u8 range;                   // 0x03
    u16 delay;                  // 0x04
} SNDLfoParam;

typedef struct SNDLfo {
    SNDLfoParam param;          // 0x00
    u16 delayCounter;           // 0x06
    u16 counter;                // 0x08
} SNDLfo;

struct SNDExChannel;
typedef void (*SNDExChannelCallback)(struct SNDExChannel *chp, int status, void *userData);

typedef struct SNDExChannel {
    u8 myNo;                    // 0x00
    u8 type;                    // 0x01: SND_EX_CHANNEL_*
    u8 envStatus;               // 0x02: SND_ENV_*
    u8 activeFlag : 1;          // 0x03
    u8 startFlag : 1;
    u8 autoSweep : 1;
    u8 syncFlag : 5;
    u8 panRange;                // 0x04
    u8 originalKey;             // 0x05
    s16 userDecay2;             // 0x06
    u8 key;                     // 0x08
    u8 velocity;                // 0x09
    s8 initPan;                 // 0x0a
    s8 userPan;                 // 0x0b
    s16 userDecay;              // 0x0c
    s16 userPitch;              // 0x0e
    s32 envDecay;               // 0x10
    s32 sweepCounter;           // 0x14
    s32 sweepLength;            // 0x18
    u8 attack;                  // 0x1c
    u8 sustain;                 // 0x1d
    u16 decay;                  // 0x1e
    u16 release;                // 0x20
    u8 prio;                    // 0x22
    u8 pan;                     // 0x23
    u16 volume;                 // 0x24
    u16 timer;                  // 0x26
    SNDLfo lfo;                 // 0x28
    s16 sweepPitch;             // 0x32
    s32 length;                 // 0x34
    SNDWaveParam wave;          // 0x38
    const void *data;           // 0x44: samples, or the PSG duty
    SNDExChannelCallback callback;  // 0x48
    void *callbackData;         // 0x4c
    struct SNDExChannel *nextLink;  // 0x50
} SNDExChannel;

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_EXCHANNEL_H
