#ifndef NITRO_SND_COMMON_SEQ_H
#define NITRO_SND_COMMON_SEQ_H

// NitroSDK snd/common/seq.h: the ARM7 sequence players and their tracks.

#include "include/nds/types.h"
#include "include/nitro/snd/common/bank.h"
#include "include/nitro/snd/common/exchannel.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_PLAYER_NUM              16
#define SND_TRACK_NUM               32
#define SND_TRACK_NUM_PER_PLAYER    16
#define SND_TRACK_CALL_STACK_DEPTH  3

typedef struct SNDTrack {
    u8 activeFlag : 1;          // 0x00
    u8 noteWait : 1;
    u8 muteFlag : 1;
    u8 tieFlag : 1;
    u8 noteFinishWait : 1;
    u8 portaFlag : 1;
    u8 cmpFlag : 1;
    u8 channelMaskFlag : 1;
    u8 panRange;                // 0x01
    u16 prgNo;                  // 0x02
    u8 volume;                  // 0x04
    u8 volume2;                 // 0x05
    s8 pitchBend;               // 0x06
    u8 bendRange;               // 0x07
    s8 pan;                     // 0x08
    s8 extPan;                  // 0x09
    s16 extFader;               // 0x0a
    s16 extPitch;               // 0x0c
    u8 attack;                  // 0x0e
    u8 decay;                   // 0x0f
    u8 sustain;                 // 0x10
    u8 release;                 // 0x11
    u8 prio;                    // 0x12
    s8 transpose;               // 0x13
    u8 portaKey;                // 0x14
    u8 portaTime;               // 0x15
    s16 sweepPitch;             // 0x16
    SNDLfoParam mod;            // 0x18
    u16 channelMask;            // 0x1e
    s32 wait;                   // 0x20
    const u8 *base;             // 0x24
    const u8 *cur;              // 0x28
    const u8 *posCallStack[SND_TRACK_CALL_STACK_DEPTH];  // 0x2c
    u8 loopCount[SND_TRACK_CALL_STACK_DEPTH];           // 0x38
    u8 callStackDepth;          // 0x3b
    SNDExChannel *channelList;  // 0x3c
} SNDTrack;

typedef struct SNDPlayer {
    u8 activeFlag : 1;          // 0x00
    u8 preparedFlag : 1;
    u8 pauseFlag : 1;
    u8 pad : 5;
    u8 myNo;                    // 0x01
    u8 padding[2];
    u8 prio;                    // 0x04
    u8 volume;                  // 0x05
    s16 extFader;               // 0x06
    u8 tracks[SND_TRACK_NUM_PER_PLAYER];    // 0x08: SNDi_Work track numbers, 0xff = none
    u16 tempo;                  // 0x18
    u16 tempoRatio;             // 0x1a
    u16 tempoCounter;           // 0x1c
    u16 padding2;
    SNDBankData *bank;          // 0x20
} SNDPlayer;

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_SEQ_H
