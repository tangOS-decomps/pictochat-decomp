#include "include/nns_sndarc.h"

const NNSSndSeqArcSeqInfo *NNS_SndSeqArcGetSeqInfo(const NNSSndSeqArc *seqArc, int index)
{
    const NNSSndSeqArcSeqInfo *info;

    if (index < 0)
        return NULL;
    if (index >= seqArc->count)
        return NULL;

    info = &seqArc->info[index];
    if (info->offset == 0xffffffff)
        return NULL;

    return info;
}
