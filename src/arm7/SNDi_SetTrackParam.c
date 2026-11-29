// decomp: module=arm7 addr=0x022c8b7c name=SNDi_SetTrackParam
// flags: -O4,s

#pragma thumb on

#include "include/snd_seq_player_arm7.h"
#include "include/nitro/snd/snd.h"

extern unsigned char *SndSeq_GetPlayerTrack(SNDSeqPlayer *player, int trackNo);

void SNDi_SetTrackParam(int playerNo, unsigned int trackBitMask, unsigned int offset, unsigned int data, int size)
{
    int i;
    SNDSeqPlayer *player = &G_03805d7c[playerNo];

    for (i = 0; i < 16 && trackBitMask != 0; i++, trackBitMask >>= 1) {
        if (trackBitMask & 1) {
            unsigned char *track = SndSeq_GetPlayerTrack(player, i);
            if (track) {
                switch (size) {
                case 1:
                    *(unsigned char *)(track + offset) = (unsigned char)data;
                    break;
                case 2:
                    *(unsigned short *)(track + offset) = (unsigned short)data;
                    break;
                case 4:
                    *(unsigned int *)(track + offset) = data;
                    break;
                }
            }
        }
    }
}
