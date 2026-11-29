// decomp: module=arm7 addr=0x022c8ac0 name=SND_InvalidateSeq
// flags: -O4,s

// Stops every active player that has a track reading sequence data in [start, end].

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

typedef struct SNDSeqTrackPos {
    unsigned char unk00[0x28];
    const unsigned char *cur;           /* +0x28 */
} SNDSeqTrackPos;

extern SNDSeqTrackPos *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);
extern void SndSeq_StopPlayer(SNDSeqPlayer *player);

void SND_InvalidateSeq(const void *start, const void *end)
{
    int i;
    int j;

    for (i = 0; i < 16; i++) {
        if (!G_03805d7c[i].activeFlag)
            continue;
        for (j = 0; j < 16; j++) {
            SNDSeqTrackPos *track = SndSeq_GetPlayerTrack(&G_03805d7c[i], j);
            if (track == 0)
                continue;
            if (start <= (const void *)track->cur && (const void *)track->cur <= end) {
                SndSeq_StopPlayer(&G_03805d7c[i]);
                break;
            }
        }
    }
}
