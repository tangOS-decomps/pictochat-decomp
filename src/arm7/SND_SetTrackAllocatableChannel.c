// decomp: module=arm7 addr=0x022c8a78 name=SND_SetTrackAllocatableChannel
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_SetTrackAllocatableChannel(int playerNo, u32 trackBitMask, u32 chBitMask)
{
    SNDPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            SNDTrack *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                track->channelMask = (u16)chBitMask;
                track->channelMaskFlag = TRUE;
            }
        }
    }
}
