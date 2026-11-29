// decomp: module=unk_autoload_0 addr=0x0232f5f0 name=NNS_SndArcGetWaveArcInfo
#include "include/nns_sndarc.h"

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
