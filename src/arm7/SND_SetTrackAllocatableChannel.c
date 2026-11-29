// decomp: module=arm7 addr=0x022c8a78 name=SND_SetTrackAllocatableChannel
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"

typedef struct SNDSeqTrackHead {
    unsigned char flags;                /* +0x00, bit 7: channel mask set */
    unsigned char unk01[0x1d];
    unsigned short channelMask;         /* +0x1e */
} SNDSeqTrackHead;

extern SNDSeqTrackHead *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);

void SND_SetTrackAllocatableChannel(int playerNo, unsigned int trackBitMask, int chBitMask)
{
    SNDSeqPlayer *player = &G_03805d7c[playerNo];
    int i;

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            SNDSeqTrackHead *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                track->channelMask = (unsigned short)chBitMask;
                track->flags |= 0x80;
            }
        }
    }
}
