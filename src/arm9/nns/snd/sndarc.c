// flags: -O4,p
#include "include/nns_sndarc.h"
#include "include/nitro/mi/memory.h"

void NNS_SndArcInitOnMemory(NNSSndArc *arc, void *data)
{
    u32 i;

    MIi_CpuCopy32(data, &arc->header, sizeof(NNSSndArcHeader));

    arc->info = (NNSSndArcInfo *)NNSi_SndArcOffsetToPtr(data, arc->header.infoOffset);
    arc->fat = (NNSSndArcFat *)NNSi_SndArcOffsetToPtr(data, arc->header.fatOffset);
    arc->symbol = NNSi_SndArcOffsetToPtr(data, arc->header.symbolDataOffset);
    arc->loadBlockSize = 0;

    for (i = 0; i < arc->fat->count; i++) {
        NNSSndArcFileInfo *file = &arc->fat->files[i];
        file->mem = NNSi_SndArcOffsetToPtr(data, file->offset);
    }

    arc->fileOpenFlag = FALSE;
    sCurrent = arc;
}

NNSSndArc *NNS_SndArcSetCurrent(NNSSndArc *arc)
{
    NNSSndArc *prev = sCurrent;
    sCurrent = arc;
    return prev;
}

NNSSndArc *NNS_SndArcGetCurrent(void)
{
    return sCurrent;
}

const NNSSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(int seqArcNo)
{
    const NNSSndArcOffsetTable *table =
        NNSi_SndArcOffsetToPtr(sCurrent->info, sCurrent->info->seqArcOffset);
    const NNSSndArc *arc;

    if (table == NULL)
        return NULL;
    if (seqArcNo < 0)
        return NULL;
    if (seqArcNo >= table->count)
        return NULL;

    arc = sCurrent;
    return NNSi_SndArcOffsetToPtr(arc->info, table->offset[seqArcNo]);
}

const NNSSndArcBankInfo *NNS_SndArcGetBankInfo(int bankNo)
{
    const NNSSndArcOffsetTable *table =
        NNSi_SndArcOffsetToPtr(sCurrent->info, sCurrent->info->bankOffset);
    const NNSSndArc *arc;

    if (table == NULL)
        return NULL;
    if (bankNo < 0)
        return NULL;
    if (bankNo >= table->count)
        return NULL;

    arc = sCurrent;
    return NNSi_SndArcOffsetToPtr(arc->info, table->offset[bankNo]);
}

const NNSSndArcWaveArcInfo *NNS_SndArcGetWaveArcInfo(int waveArcNo)
{
    const NNSSndArcOffsetTable *table =
        NNSi_SndArcOffsetToPtr(sCurrent->info, sCurrent->info->waveArcOffset);
    const NNSSndArc *arc;

    if (table == NULL)
        return NULL;
    if (waveArcNo < 0)
        return NULL;
    if (waveArcNo >= table->count)
        return NULL;

    arc = sCurrent;
    return NNSi_SndArcOffsetToPtr(arc->info, table->offset[waveArcNo]);
}

const NNSSndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int playerNo)
{
    const NNSSndArcOffsetTable *table =
        NNSi_SndArcOffsetToPtr(sCurrent->info, sCurrent->info->playerOffset);
    const NNSSndArc *arc;

    if (table == NULL)
        return NULL;
    if (playerNo < 0)
        return NULL;
    if (playerNo >= table->count)
        return NULL;

    arc = sCurrent;
    return NNSi_SndArcOffsetToPtr(arc->info, table->offset[playerNo]);
}

u32 NNS_SndArcGetFileSize(u32 fileId)
{
    const NNSSndArcFat *fat = sCurrent->fat;

    if (fileId >= fat->count)
        return 0;

    return fat->files[fileId].size;
}

#define FS_SEEK_SET 0

s32 NNSi_SndArcReadFile(u32 fileId, void *buffer, s32 size, s32 offset)
{
    NNSSndArc *arc = sCurrent;
    const NNSSndArcFileInfo *file;
    s32 blockSize;
    s32 total;
    s32 len;

    if (fileId >= arc->fat->count)
        return -1;

    file = &arc->fat->files[fileId];

    blockSize = arc->loadBlockSize;
    if (blockSize == 0)
        blockSize = size;

    total = 0;
    while (total < size) {
        len = size - total;
        if (len > blockSize)
            len = blockSize;
        if (len > file->size - offset)
            len = file->size - offset;
        if (len == 0)
            break;

        if (!FS_SeekFile(&arc->file, file->offset + offset, FS_SEEK_SET))
            return -1;

        len = FS_ReadFile(&arc->file, buffer, len);
        if (len < 0)
            return len;

        total += len;
        offset += len;
        buffer = (u8 *)buffer + len;
    }

    return total;
}

void *NNS_SndArcGetFileAddress(u32 fileId)
{
    const NNSSndArcFat *fat = sCurrent->fat;

    if (fileId >= fat->count)
        return NULL;

    return fat->files[fileId].mem;
}

void NNSi_SndArcSetFileAddress(u32 fileId, void *address)
{
    sCurrent->fat->files[fileId].mem = address;
}
