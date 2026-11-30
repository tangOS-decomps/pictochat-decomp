// decomp: module=arm7 addr=0x022c8a34 name=SND_SetTrackMute
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_SetTrackMute(int playerNo, u32 trackBitMask, int muteMode)
{
    SNDPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track)
                SndSeq_SetTrackMute(track, player, muteMode);
        }
    }
}
