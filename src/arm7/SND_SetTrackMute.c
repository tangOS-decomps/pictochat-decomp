// decomp: module=arm7 addr=0x022c8a34 name=SND_SetTrackMute
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

extern void *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);
extern void SndSeq_SetTrackMute(void *track, SNDSeqPlayer *player, int flag);

void SND_SetTrackMute(int playerNo, unsigned int trackBitMask, int flag)
{
    SNDSeqPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            void *track = SndSeq_GetPlayerTrack(player, i);
            if (track)
                SndSeq_SetTrackMute(track, player, flag);
        }
    }
}
