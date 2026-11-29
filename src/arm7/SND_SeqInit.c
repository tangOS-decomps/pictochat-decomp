// decomp: module=arm7 addr=0x022c8674 name=SND_SeqInit
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

// Marks every player and track free and numbers the players.

#pragma thumb on
#pragma opt_strength_reduction off

void SND_SeqInit(void)
{
    int i;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        G_03805d7c[i].activeFlag = FALSE;
        G_03805d7c[i].myNo = (u8)i;
    }
    for (i = 0; i < SND_TRACK_NUM; i++) {
        G_03805fbc[i].activeFlag = FALSE;
    }
}
