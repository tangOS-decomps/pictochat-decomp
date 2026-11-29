#ifndef NITRO_SND_COMMON_BANK_H
#define NITRO_SND_COMMON_BANK_H

// NitroSDK snd/common/bank.h: the instrument bank and wave archive files both
// CPUs read, and the bank functions each side has. One definition for every
// user; the older flat headers (snd_bank.h, nns_sndarc.h) include this one.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SND_BANK_TO_WAVEARC_MAX 4
#define SND_INST_MAX_KEYSPLIT   8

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

// Header every SDK sound data file (bank, wave archive, sequence) starts with.
typedef struct SNDBinaryFileHeader {
    char signature[4];          // 0x00
    u16 byteOrder;              // 0x04
    u16 version;                // 0x06
    u32 fileSize;               // 0x08
    u16 headerSize;             // 0x0c
    u16 dataBlocks;             // 0x0e
} SNDBinaryFileHeader;

typedef struct SNDBinaryBlockHeader {
    u32 kind;                   // 0x00
    u32 size;                   // 0x04
} SNDBinaryBlockHeader;

// One wave sample: its playback parameters, then the samples themselves.
typedef struct SNDWaveParam {
    u8 format;                  // 0x00
    u8 loopEnable;              // 0x01
    u16 rate;                   // 0x02
    u16 timer;                  // 0x04
    u16 loopStart;              // 0x06
    u32 loopLen;                // 0x08
} SNDWaveParam;

typedef struct SNDWaveData {
    SNDWaveParam param;         // 0x00
    u8 samples[];               // 0x0c
} SNDWaveData;

struct SNDWaveArc;

// A bank's slot for one wave archive; every bank using an archive is chained
// from the archive's topLink through these.
typedef struct SNDWaveArcLink {
    struct SNDWaveArc *waveArc;
    struct SNDWaveArcLink *next;
} SNDWaveArcLink;

typedef struct SNDBankData {
    SNDBinaryFileHeader fileHeader;                     // 0x00
    SNDBinaryBlockHeader blockHeader;                   // 0x10
    SNDWaveArcLink waveArcLink[SND_BANK_TO_WAVEARC_MAX];  // 0x18
    u32 instCount;                                      // 0x38
    u32 instOffset[];                                   // 0x3c: type in the low byte, offset above
} SNDBankData;

typedef struct SNDWaveArc {
    SNDBinaryFileHeader fileHeader;     // 0x00
    SNDBinaryBlockHeader blockHeader;   // 0x10
    SNDWaveArcLink *topLink;            // 0x18
    u32 reserved[7];                    // 0x1c
    u32 waveCount;                      // 0x38
    u32 waveOffset[];                   // 0x3c: below main RAM an offset into
                                        // the file, else an address; loaded
                                        // singly, the file offsets follow
} SNDWaveArc;

typedef struct SNDInstParam {
    u16 wave[2];                // 0x00: wave number, wave archive slot
    u8 originalKey;             // 0x04
    u8 attack;                  // 0x05
    u8 decay;                   // 0x06
    u8 sustain;                 // 0x07
    u8 release;                 // 0x08
    u8 pan;                     // 0x09
} SNDInstParam;

typedef struct SNDInstData {
    u8 type;                    // 0x00
    u8 padding;
    SNDInstParam param;         // 0x02
} SNDInstData;

typedef struct SNDDrumSet {
    u8 min;
    u8 max;
    SNDInstData instOffset[];
} SNDDrumSet;

typedef struct SNDKeySplit {
    u8 key[SND_INST_MAX_KEYSPLIT];
    SNDInstData instOffset[];
} SNDKeySplit;

typedef struct SNDInstPos {
    u32 prgNo;
    u32 index;
} SNDInstPos;

const void *SND_GetWaveDataAddress(const SNDWaveArc *waveArc, int index);

#ifdef SDK_ARM9
void SND_DestroyBank(SNDBankData *bank);
void SND_DestroyWaveArc(SNDWaveArc *waveArc);
void SND_SetWaveDataAddress(SNDWaveArc *waveArc, int index, const void *address);
SNDInstPos SND_GetFirstInstDataPos(const SNDBankData *bank);
BOOL SND_GetNextInstData(const SNDBankData *bank, SNDInstData *inst, SNDInstPos *pos);
#endif

#ifdef SDK_ARM7
struct SNDExChannel;
BOOL SND_ReadInstData(const SNDBankData *bank, int prgNo, int key, SNDInstData *inst);
BOOL SND_NoteOn(struct SNDExChannel *chp, int key, int velocity, s32 length,
                const SNDBankData *bank, const SNDInstData *inst);
#endif

#ifdef __cplusplus
}
#endif

#endif // NITRO_SND_COMMON_BANK_H
