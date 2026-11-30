// decomp: module=arm7 addr=0x022c8e0c name=SndSeq_ClosePlayerTrack
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

// Closes slot trackNo of a player: releases and frees the track's channels,
// marks the SNDi_Work track free and empties the slot (0xff).

#pragma thumb on

void SndSeq_ClosePlayerTrack(SNDPlayer *player, int trackNo)
{
    SNDTrack *track = SndSeq_GetPlayerTrack(player, trackNo);

    if (track == NULL) {
        return;
    }
    SndSeq_ReleaseTrackChannels(track, player, -1);
    SndSeq_FreeTrackChannels(track);

    G_03805fbc[player->tracks[trackNo]].activeFlag = FALSE;
    player->tracks[trackNo] = 0xff;
}
