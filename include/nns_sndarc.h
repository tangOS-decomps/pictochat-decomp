#ifndef NNS_SNDARC_H
#define NNS_SNDARC_H

// NitroSystem sound archive (SDAT): the archive header, the file allocation
// table and the info block, plus the "current archive" every NNS_SndArc call
// works on.

#include "include/nns_sndheap.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NNSSndArcHeader {
    char signature[4];          // 0x00: "SDAT"
    u16 byteOrder;              // 0x04
    u16 version;                // 0x06
    u32 fileSize;               // 0x08
    u16 headerSize;             // 0x0c
    u16 dataBlocks;             // 0x0e
    u32 symbolDataOffset;       // 0x10
    u32 symbolDataSize;         // 0x14
    u32 infoOffset;             // 0x18
    u32 infoSize;               // 0x1c
    u32 fatOffset;              // 0x20
    u32 fatSize;                // 0x24
    u32 fileImageOffset;        // 0x28
    u32 fileImageSize;          // 0x2c
} NNSSndArcHeader;

typedef struct NNSSndArcFileInfo {
    u32 offset;                 // 0x00: from the start of the archive
    u32 size;                   // 0x04
    void *mem;                  // 0x08: address once the file is in memory
    u32 reserved;               // 0x0c
} NNSSndArcFileInfo;

typedef struct NNSSndArcFat {
    char signature[4];          // 0x00: "FAT "
    u32 blockSize;              // 0x04
    u32 count;                  // 0x08
    NNSSndArcFileInfo files[1]; // 0x0c
} NNSSndArcFat;

// Every info table is a count followed by offsets from the info block.
typedef struct NNSSndArcOffsetTable {
    u32 count;
    u32 offset[1];
} NNSSndArcOffsetTable;

typedef struct NNSSndArcInfo {
    char signature[4];          // 0x00: "INFO"
    u32 blockSize;              // 0x04
    u32 seqOffset;              // 0x08
    u32 seqArcOffset;           // 0x0c
    u32 bankOffset;             // 0x10
    u32 waveArcOffset;          // 0x14
    u32 playerOffset;           // 0x18
    u32 groupOffset;            // 0x1c
    u32 player2Offset;          // 0x20
    u32 strmOffset;             // 0x24
} NNSSndArcInfo;

typedef struct NNSSndArc {
    NNSSndArcHeader header;     // 0x00
    BOOL fileOpenFlag;          // 0x30
    u8 file[0x48];              // 0x34: FSFile the archive is read through
    u8 unk_7c[8];
    NNSSndArcFat *fat;          // 0x84
    void *symbol;               // 0x88
    NNSSndArcInfo *info;        // 0x8c
    s32 loadBlockSize;          // 0x90: 0 reads a file in one go
} NNSSndArc;

// Turns an offset inside the archive image into a pointer; 0 means absent.
static inline void *NNSi_SndArcOffsetToPtr(const void *base, u32 offset)
{
    return offset == 0 ? NULL : (void *)((u8 *)base + offset);
}

// Records the info tables point at.
typedef struct NNSSndArcSeqArcInfo {
    u32 fileId;                 // 0x00
} NNSSndArcSeqArcInfo;

#define SND_BANK_TO_WAVEARC_MAX 4

typedef struct NNSSndArcBankInfo {
    u32 fileId;                                 // 0x00
    u16 waveArcNo[SND_BANK_TO_WAVEARC_MAX];     // 0x04: 0xffff = none
} NNSSndArcBankInfo;

#define NNS_SND_ARC_WAVEARC_SINGLE_LOAD 1       // load waves one by one

typedef struct NNSSndArcWaveArcInfo {
    u32 fileId:24;
    u32 flags:8;
} NNSSndArcWaveArcInfo;

typedef struct NNSSndArcPlayerInfo {
    u8 seqMax;                  // 0x00
    u8 padding;
    u16 allocChBitFlag;         // 0x02
    u32 heapSize;               // 0x04: per sequence, 0 = no heap
} NNSSndArcPlayerInfo;

// What NNS_SndArcLoad* reads off sndarc.c's load flags.
#define NNS_SND_ARC_LOAD_SEQ    (1 << 0)
#define NNS_SND_ARC_LOAD_BANK   (1 << 1)
#define NNS_SND_ARC_LOAD_WAVE   (1 << 2)
#define NNS_SND_ARC_LOAD_SEQARC (1 << 3)

enum {
    NNS_SND_ARC_LOAD_SUCCESS = 0,
    NNS_SND_ARC_LOAD_ERR_INVALID_BANK_NO = 4,
    NNS_SND_ARC_LOAD_ERR_INVALID_WAVEARC_NO = 5,
    NNS_SND_ARC_LOAD_ERR_NO_MEMORY_BANK = 8,
    NNS_SND_ARC_LOAD_ERR_NO_MEMORY_WAVEARC = 9
};

// SDK sound data (SND bank and wave archive files).
typedef struct SNDBinaryFileHeader {
    char signature[4];          // 0x00
    u16 byteOrder;              // 0x04
    u16 version;                // 0x06
    u32 fileSize;               // 0x08
    u16 headerSize;             // 0x0c
    u16 dataBlocks;             // 0x0e
} SNDBinaryFileHeader;

typedef struct SNDWaveArc {
    SNDBinaryFileHeader fileHeader;     // 0x00
    u8 blockHeader[8];                  // 0x10
    u32 reserved[8];                    // 0x18
    u32 waveCount;                      // 0x38
    u32 waveOffset[1];                  // 0x3c: then, once loaded singly, the file offsets
} SNDWaveArc;

typedef struct SNDBankData SNDBankData;

// Sequence archive file: a table of sequences sharing one data block.
typedef struct NNSSndSeqArcSeqInfo {
    u32 offset;                 // 0x00: from baseOffset, -1 = empty slot
    u16 bankNo;                 // 0x04
    u8 volume;                  // 0x06
    u8 channelPrio;             // 0x07
    u8 playerPrio;              // 0x08
    u8 playerNo;                // 0x09
    u16 reserved;
} NNSSndSeqArcSeqInfo;

typedef struct NNSSndSeqArc {
    SNDBinaryFileHeader fileHeader;     // 0x00
    u8 blockHeader[8];                  // 0x10
    u32 baseOffset;                     // 0x18: sequence data, from the file start
    u32 count;                          // 0x1c
    NNSSndSeqArcSeqInfo info[1];        // 0x20
} NNSSndSeqArc;

const NNSSndSeqArcSeqInfo *NNS_SndSeqArcGetSeqInfo(const NNSSndSeqArc *seqArc, int index);

typedef struct SNDInstPos {
    u32 prgNo;
    u32 index;
} SNDInstPos;

#define SND_INST_PCM 1

typedef struct SNDInstData {
    u8 type;                    // 0x00
    u8 padding;
    u16 wave[2];                // 0x02: wave number, wave archive slot
    u8 param[6];
} SNDInstData;

extern NNSSndArc *G_023bf010;
#define sCurrent G_023bf010

void MIi_CpuCopy32(const void *src, void *dst, u32 size);    // MIi_CpuCopy32
BOOL FS_SeekFile(void *file, s32 offset, int origin);      // FS_SeekFile
s32 FS_ReadFile(void *file, void *dst, s32 len);           // FS_ReadFile

void DC_StoreRange(void *start, u32 size);                  // DC_StoreRange
void MI_CpuFill8(void *dst, int value, u32 size);          // MI_CpuFill8
void MI_CpuCopy8(const void *src, void *dst, u32 size);    // MI_CpuCopy8
void FUN_02337fa0(SNDBankData *bank, int index, SNDWaveArc *waveArc);    // SND_AssignWaveArc
void SND_InvalidateBank(void *start, void *end);                  // SND_InvalidateBankData
void SND_InvalidateWave(void *start, void *end);                  // SND_InvalidateWaveData
void SND_DestroyBank(SNDBankData *bank);                       // SND_DestroyBank
void SND_DestroyWaveArc(SNDWaveArc *waveArc);                     // SND_DestroyWaveArc
u32 GetContextField14(const SNDWaveArc *waveArc);                // SND_GetWaveDataCount
void SND_SetWaveDataAddress(SNDWaveArc *waveArc, int index, const void *address);  // SND_SetWaveDataAddress
const void *SND_GetWaveDataAddress(const SNDWaveArc *waveArc, int index);         // SND_GetWaveDataAddress
SNDInstPos SND_GetFirstInstDataPos(const SNDBankData *bank);           // SND_GetFirstInstDataPos
BOOL SND_GetNextInstData(const SNDBankData *bank, SNDInstData *inst, SNDInstPos *pos);  // SND_GetNextInstData
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 state);

void NNS_SndArcInitOnMemory(NNSSndArc *arc, void *data);
NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc);
NNSSndArc *NNS_SndArcGetCurrent(void);
const NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(int seqArcNo);
const NNSSndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo);
const NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo);
const NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int playerNo);
u32 NNS_SndArcGetFileSize(u32 fileId);
s32 NNSi_SndArcReadFile(u32 fileId, void *buffer, s32 size, s32 offset);
void *NNS_SndArcGetFileAddress(u32 fileId);
void NNSi_SndArcSetFileAddress(u32 fileId, void *address);

BOOL NNS_SndArcPlayerSetup(NNSSndHeapHandle heap);
BOOL NNSi_SndArcPlayerStartSeqArc(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio,
                                  const NNSSndSeqArcSeqInfo *info, const NNSSndSeqArc *seqArc,
                                  int seqArcNo, int index);
BOOL NNS_SndArcPlayerStartSeqArc(NNSSndHandle *handle, int seqArcNo, int index);
BOOL NNS_SndArcPlayerStartSeqArcEx(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio,
                                   int seqArcNo, int index);

// sndarc_loader.c
int NNSi_SndArcLoadBank(int bankNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                        SNDBankData **pData);
int NNSi_SndArcLoadWaveArc(int waveArcNo, u32 loadFlag, NNSSndHeapHandle heap, BOOL bSetAddr,
                           SNDWaveArc **pData);
void *NNSi_SndArcLoadFile(u32 fileId, NNSSndHeapDisposeCallback callback, u32 data1, u32 data2,
                          NNSSndHeapHandle heap);
SNDBankData *NNSi_SndArcLoadBankFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
SNDWaveArc *NNSi_SndArcLoadWaveArcFile(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);
SNDWaveArc *NNSi_SndArcLoadWaveArcTable(u32 fileId, NNSSndHeapHandle heap, BOOL bSetAddr);  // LoadWaveArcTable, not matched yet
BOOL NNSi_SndArcLoadSingleWave(SNDWaveArc *waveArc, u32 index, u32 fileId, NNSSndHeapHandle heap);
BOOL NNSi_SndArcLoadWaves(SNDWaveArc *waveArc, const SNDBankData *bank, int slot, u32 fileId,
                          NNSSndHeapHandle heap);
void NNSi_SndArcDisposeFileAddress(void *mem, NNSSndArc *arc, u32 fileId);
void NNSi_SndArcBankDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
void NNSi_SndArcWaveArcTableDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
void NNSi_SndArcWaveArcDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);
void NNSi_SndArcSingleWaveDisposeCallback(void *mem, u32 size, u32 data1, u32 data2);

#ifdef __cplusplus
}
#endif

#endif // NNS_SNDARC_H
