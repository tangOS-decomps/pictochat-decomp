// decomp: module=arm7 addr=0x022c8dec name=SndSeq_GetPlayerTrack
#include "include/snd_seq_player_arm7.h"

// Returns the SNDi_Work track the player's slot trackNo points at, or NULL when
// the slot is out of range or empty (0xff).

#pragma thumb on
SNDTrack *SndSeq_GetPlayerTrack(const SNDPlayer *player, int trackNo)
{
    u32 trackIndex;
    if (trackNo > SND_TRACK_NUM_PER_PLAYER - 1) return NULL;
    trackIndex = player->tracks[trackNo];
    if (trackIndex == 0xff) return NULL;
    return &G_03805fbc[trackIndex];
}
