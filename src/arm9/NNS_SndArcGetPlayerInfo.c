// decomp: module=unk_autoload_0 addr=0x0232f63c name=NNS_SndArcGetPlayerInfo
#include "include/nns_sndarc.h"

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
