// decomp: module=arm7 addr=0x022c88f4 name=SND_StartPreparedSeq
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_StartPreparedSeq(int playerNo)
{
    G_03805d7c[playerNo].preparedFlag = 1;
}
