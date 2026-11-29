// decomp: module=arm7 addr=0x022c8ac0 name=SND_InvalidateSeq
// flags: -O4,s

// Stops every active player that has a track reading sequence data in [start, end].

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

void SND_InvalidateSeq(const void *start, const void *end)
{
    int i;
    int j;

    for (i = 0; i < SND_PLAYER_NUM; i++) {
        if (!G_03805d7c[i].activeFlag)
            continue;
        for (j = 0; j < SND_TRACK_NUM_PER_PLAYER; j++) {
            SNDTrack *track = SndSeq_GetPlayerTrack(&G_03805d7c[i], j);
            if (track == NULL)
                continue;
            if (start <= (const void *)track->cur && (const void *)track->cur <= end) {
                SndSeq_StopPlayer(&G_03805d7c[i]);
                break;
            }
        }
    }
}
