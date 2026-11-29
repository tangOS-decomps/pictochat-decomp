// decomp: module=unk_autoload_0 addr=0x0232f4ac name=NNS_SndArcInitOnMemory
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
