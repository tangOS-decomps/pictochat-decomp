// decomp: module=unk_autoload_0 addr=0x0232fdec name=NNS_SndArcPlayerStartSeqArc
#include "include/nns_sndarc.h"

BOOL NNS_SndArcPlayerStartSeqArc(NNSSndHandle *handle, int seqArcNo, int index)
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

    return NNSi_SndArcPlayerStartSeqArc(handle, info->playerNo, info->bankNo, info->playerPrio, info, seqArc,
                        seqArcNo, index);
}
