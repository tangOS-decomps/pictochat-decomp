// decomp: module=arm7 addr=0x022c8b18 name=SND_InvalidateBank
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

extern void SndSeq_StopPlayer(SNDSeqPlayer *player);

void SND_InvalidateBank(const void *start, const void *end)
{
    int i;

    for (i = 0; i < 16; i++) {
        SNDSeqPlayer *player = &G_03805d7c[i];
        if (player->activeFlag && start <= player->bank && player->bank <= end)
            SndSeq_StopPlayer(player);
    }
}
