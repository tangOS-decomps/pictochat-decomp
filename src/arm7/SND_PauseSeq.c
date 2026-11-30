// decomp: module=arm7 addr=0x022c896c name=SND_PauseSeq
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_PauseSeq(int playerNo, BOOL flag)
{
    SNDPlayer *player = &G_03805d7c[playerNo];

    player->pauseFlag = (u8)flag;
    if (flag) {
        int i;
        for (i = 0; i < SND_TRACK_NUM_PER_PLAYER; i++) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                SndSeq_ReleaseTrackChannels(track, player, 127);
                SndSeq_FreeTrackChannels(track);
            }
        }
    }
}
