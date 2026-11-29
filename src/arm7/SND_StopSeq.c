// decomp: module=arm7 addr=0x022c8930 name=SND_StopSeq
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_StopSeq(int playerNo)
{
    SNDPlayer *player = &G_03805d7c[playerNo];

    if (player->activeFlag) {
        SndSeq_StopPlayer(player);
        if (G_03805838 != NULL)
            G_03805838->playerStatus &= ~(1 << playerNo);
    }
}
