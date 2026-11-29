// decomp: module=arm7 addr=0x022c890c name=SND_StartSeq
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

extern void FUN_022c878c(int playerNo, const void *seqBase, unsigned int seqOffset, void *bank);

void SND_StartSeq(int playerNo, const void *seqBase, unsigned int seqOffset, void *bank)
{
    FUN_022c878c(playerNo, seqBase, seqOffset, bank);
    G_03805d7c[playerNo].preparedFlag = 1;
}
