#ifndef NNS_SNDARC_H
#define NNS_SNDARC_H

// NitroSystem sound archive (SDAT): the archive header, the file allocation
// table and the info block, plus the "current archive" every NNS_SndArc call
// works on.

#include "include/nns_snd.h"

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

// Records the info tables point at; only their addresses are used here.
typedef struct NNSSndArcSeqArcInfo NNSSndArcSeqArcInfo;
typedef struct NNSSndArcBankInfo NNSSndArcBankInfo;
typedef struct NNSSndArcWaveArcInfo NNSSndArcWaveArcInfo;
typedef struct NNSSndArcPlayerInfo NNSSndArcPlayerInfo;

extern NNSSndArc *G_023bf010;
#define sCurrent G_023bf010

void FUN_02337454(const void *src, void *dst, u32 size);    // MIi_CpuCopy32
BOOL FUN_02338a3c(void *file, s32 offset, int origin);      // FS_SeekFile
s32 FUN_02338a54(void *file, void *dst, s32 len);           // FS_ReadFile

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

#ifdef __cplusplus
}
#endif

#endif // NNS_SNDARC_H
