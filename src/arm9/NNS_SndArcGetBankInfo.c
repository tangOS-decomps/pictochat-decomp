// decomp: module=unk_autoload_0 addr=0x0232f5a4 name=NNS_SndArcGetBankInfo
#include "include/nns_sndarc.h"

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
