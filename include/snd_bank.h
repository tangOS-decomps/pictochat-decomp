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
    u32 instOffset[1];
} SNDBankData;

// Every bank that uses this archive is chained from topLink.
typedef struct SNDWaveArc {
    u8 fileHeader[0x10];
    u8 blockHeader[8];
    SNDWaveArcLink *topLink;
    u32 reserved[7];
    u32 waveCount;
    u32 waveOffset[1];
} SNDWaveArc;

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
