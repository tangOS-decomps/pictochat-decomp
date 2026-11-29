// decomp: module=unk_autoload_0 addr=0x0232ed58 name=NNSi_SndInsertPrioList
#include "include/nns_snd.h"

// Keeps the priority list sorted, lowest first (the first to be bumped).
void NNSi_SndInsertPrioList(NNSSndSeqPlayer *seqPlayer)
{
    NNSSndSeqPlayer *next = NULL;

    while ((next = (NNSSndSeqPlayer *)NNS_FndGetNextListObject(&sPrioList, next)) != NULL) {
        if (seqPlayer->prio < next->prio)
            break;
    }
    NNS_FndInsertListObject(&sPrioList, next, seqPlayer);
}
