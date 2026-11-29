// decomp: module=arm7 addr=0x022c8e48 name=SndSeq_StopPlayer
// flags: -O4,s

// Closes all 16 tracks of a player and clears its active flag.

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

extern void SndSeq_ClosePlayerTrack(SNDSeqPlayer *player, int trackNo);

void SndSeq_StopPlayer(SNDSeqPlayer *player)
{
    int i;

    for (i = 0; i < 16; i++)
        SndSeq_ClosePlayerTrack(player, i);
    player->activeFlag = 0;
}
