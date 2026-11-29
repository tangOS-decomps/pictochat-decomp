// decomp: module=unk_autoload_0 addr=0x0232edc4 name=NNSi_SndAllocSeqPlayer
#include "include/nns_snd.h"

// Takes a free sequence player, or stops the lowest-priority one if it ranks
// no higher than prio.
NNSSndSeqPlayer *NNSi_SndAllocSeqPlayer(int prio)
{
    NNSSndSeqPlayer *seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sFreeList, NULL);

    if (seqPlayer == NULL) {
        seqPlayer = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, NULL);
        if (prio < seqPlayer->prio)
            return NULL;
        NNSi_SndForceStopSeq(seqPlayer);
    }

    NNS_FndRemoveListObject(&sFreeList, seqPlayer);
    seqPlayer->prio = prio;
    NNSi_SndInsertPrioList(seqPlayer);
    return seqPlayer;
}
