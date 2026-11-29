// decomp: module=arm7 addr=0x022c896c name=SND_PauseSeq
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

extern void *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);
extern void SndSeq_ReleaseTrackChannels(void *track, SNDSeqPlayer *player, int release);
extern void SndSeq_FreeTrackChannels(void *track);

void SND_PauseSeq(int playerNo, int flag)
{
    SNDSeqPlayer *player = &G_03805d7c[playerNo];

    player->pauseFlag = (unsigned char)flag;
    if (flag) {
        int i;
        for (i = 0; i < 16; i++) {
            void *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                SndSeq_ReleaseTrackChannels(track, player, 127);
                SndSeq_FreeTrackChannels(track);
            }
        }
    }
}
