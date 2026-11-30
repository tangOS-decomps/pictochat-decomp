// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_StartPreparedSeq(int playerNo)
{
    G_03805d7c[playerNo].preparedFlag = 1;
}
