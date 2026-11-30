// flags: -O4,p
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

BOOL NNSi_SndArcPlayerStartSeqArc(NNSSndHandle *handle, int playerNo, int bankNo, int playerPrio,
                  const NNSSndSeqArcSeqInfo *info, const NNSSndSeqArc *seqArc,
                  int seqArcNo, int index)
{
    NNSSndSeqPlayer *player = NNSi_SndPlayerAllocSeqPlayer(handle, playerNo, playerPrio);
    NNSSndHeapHandle heap;
    SNDBankData *bank;

    if (player == NULL)
        return FALSE;

    heap = NNSi_SndAllocPlayerHeap(playerNo, player);
    if (NNSi_SndArcLoadBank(bankNo, NNS_SND_ARC_LOAD_BANK | NNS_SND_ARC_LOAD_WAVE, heap, FALSE, &bank)
        != NNS_SND_ARC_LOAD_SUCCESS) {
        NNSi_SndPlayerFreeSeqPlayer(player);
        return FALSE;
    }

    NNSi_SndPlayerStartSeq(player, (const u8 *)seqArc + seqArc->baseOffset, info->offset, bank);
    NNS_SndPlayerSetVolume(handle, info->volume);
    NNS_SndPlayerSetChannelPriority(handle, info->channelPrio);
    NNSi_SndPlayerSetSeqArcNo(handle, seqArcNo, index);
    return TRUE;
}
