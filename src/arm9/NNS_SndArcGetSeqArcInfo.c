// decomp: module=unk_autoload_0 addr=0x0232f558 name=NNS_SndArcGetSeqArcInfo
#include "include/nns_sndarc.h"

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
