// decomp: module=unk_autoload_0 addr=0x0232feac name=NNSi_SndArcPlayerStartSeqArc
#include "include/nns_sndarc.h"

void NNSi_SndPlayerFreeSeqPlayer(NNSSndSeqPlayer *seqPlayer);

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
