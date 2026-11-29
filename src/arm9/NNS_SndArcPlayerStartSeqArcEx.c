// decomp: module=unk_autoload_0 addr=0x0232fe40 name=NNS_SndArcPlayerStartSeqArcEx
#include "include/nns_sndarc.h"

// Like NNS_SndArcPlayerStartSeqArc, but a playerNo, bankNo or playerPrio of
// -1 or less takes the value stored with the sequence.
BOOL NNS_SndArcPlayerStartSeqArcEx(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio,
                  int seqArcNo, int index)
{
    const NNSSndArcSeqArcInfo *seqArcInfo = NNS_SndArcGetSeqArcInfo(seqArcNo);
    const NNSSndSeqArc *seqArc;
    const NNSSndSeqArcSeqInfo *info;

    if (seqArcInfo == NULL)
        return FALSE;

    seqArc = NNS_SndArcGetFileAddress(seqArcInfo->fileId);
    if (seqArc == NULL)
        return FALSE;

    info = NNS_SndSeqArcGetSeqInfo(seqArc, index);
    if (info == NULL)
        return FALSE;

    if (playerPrio < 0)
        playerPrio = info->playerPrio;
    if (bankNo < 0)
        bankNo = info->bankNo;
    if (playerNo < 0)
        playerNo = info->playerNo;

    return NNSi_SndArcPlayerStartSeqArc(handle, playerNo, bankNo, playerPrio, info, seqArc, seqArcNo, index);
}
