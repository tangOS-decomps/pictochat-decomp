// decomp: module=unk_autoload_0 addr=0x0232f6a8 name=NNSi_SndArcReadFile
#include "include/nns_sndarc.h"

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
