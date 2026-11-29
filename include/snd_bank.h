#ifndef SND_BANK_H
#define SND_BANK_H

// NitroSDK snd_bank.c: instrument banks and the wave archives they link to.

#include "include/game_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_BANK_TO_WAVEARC_MAX 4

struct SNDWaveArc;

typedef struct SNDWaveArcLink {
    struct SNDWaveArc *waveArc;
    struct SNDWaveArcLink *next;
} SNDWaveArcLink;

typedef struct SNDBankData {
    u8 fileHeader[0x10];
    u8 blockHeader[8];
    SNDWaveArcLink waveArcLink[SND_BANK_TO_WAVEARC_MAX];
    u32 instCount;
    u32 instOffset[];
} SNDBankData;

// Every bank that uses this archive is chained from topLink.
typedef struct SNDWaveArc {
    u8 fileHeader[0x10];
    u8 blockHeader[8];
    SNDWaveArcLink *topLink;
    u32 reserved[7];
    u32 waveCount;
    u32 waveOffset[];
} SNDWaveArc;

enum {
    SND_INST_INVALID = 0,
    SND_INST_PCM = 1,
    SND_INST_PSG = 2,
    SND_INST_NOISE = 3,
    SND_INST_DIRECTPCM = 4,
    SND_INST_NULL = 5,
    SND_INST_DRUM_SET = 16,
    SND_INST_KEY_SPLIT = 17
};

#define SND_INST_MAX_KEYSPLIT 8

typedef struct SNDInstParam {
    u16 wave[2];
    u8 original_key;
    u8 attack;
    u8 decay;
    u8 sustain;
    u8 release;
    u8 pan;
} SNDInstParam;

typedef struct SNDInstData {
    u8 type;
    u8 padding_;
    SNDInstParam param;
} SNDInstData;

typedef struct SNDDrumSet {
    u8 min;
    u8 max;
    SNDInstData instOffset[1];
} SNDDrumSet;

typedef struct SNDKeySplit {
    u8 key[SND_INST_MAX_KEYSPLIT];
    SNDInstData instOffset[1];
} SNDKeySplit;

typedef struct SNDInstPos {
    u32 prgNo;
    u32 index;
} SNDInstPos;

void SNDi_LockMutex(void);
void SNDi_UnlockMutex(void);
void DC_StoreRange(const void *start, u32 size);

#ifdef __cplusplus
}
#endif

#endif // SND_BANK_H
