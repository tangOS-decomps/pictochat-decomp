// decomp: module=unk_autoload_0 addr=0x0232fd90 name=NNS_SndArcPlayerSetup
#include "include/nns_sndarc.h"

BOOL NNS_SndArcPlayerSetup(NNSSndHeapHandle heap)
{
    const NNSSndArcPlayerInfo *info;
    int playerNo;
    int i;

    // The result is unused; the call is all that is left of a check that an
    // archive has been set up.
    NNS_SndArcGetCurrent();

    for (playerNo = 0; playerNo < NNS_SND_PLAYER_NUM; playerNo++) {
        info = NNS_SndArcGetPlayerInfo(playerNo);
        if (info == NULL)
            continue;

        NNS_SndPlayerSetPlayableSeqCount(playerNo, info->seqMax);
        NNS_SndPlayerSetAllocatableChannel(playerNo, info->allocChBitFlag);

        if (info->heapSize != 0 && heap != NULL) {
            for (i = 0; i < info->seqMax; i++) {
                if (!NNS_SndPlayerCreateHeap(playerNo, heap, info->heapSize))
                    return FALSE;
            }
        }
    }

    return TRUE;
}
