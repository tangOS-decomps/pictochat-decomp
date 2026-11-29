// decomp: module=unk_autoload_0 addr=0x0232ec2c name=NNSi_SndPlayerStartSeq
#include "include/nns_snd.h"

void NNSi_SndPlayerStartSeq(NNSSndSeqPlayer *seqPlayer, const void *seqBase, u32 seqOffset,
                            const void *bank)
{
    NNSiSndPlayer *player = seqPlayer->player;

    SND_PrepareSeq(seqPlayer->playerNo, seqBase, seqOffset, bank);
    if (player->allocChBitFlag != 0)
        SND_SetTrackAllocatableChannel(seqPlayer->playerNo, 0xffff, player->allocChBitFlag);

    NNSi_SndInitPlayer(seqPlayer);
    seqPlayer->commandTag = SND_GetCurrentCommandTag();
    seqPlayer->startFlag = TRUE;
    seqPlayer->status = NNS_SND_SEQ_PLAYER_STATUS_PLAY;
}
