// decomp: module=arm7 addr=0x022c8b18 name=SND_InvalidateBank
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_InvalidateBank(const void *start, const void *end)
{
    int i;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        SNDPlayer *player = &G_03805d7c[i];
        if (player->activeFlag && start <= (const void *)player->bank && (const void *)player->bank <= end)
            SndSeq_StopPlayer(player);
    }
}
