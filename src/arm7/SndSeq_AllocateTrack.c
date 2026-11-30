// decomp: module=arm7 addr=0x022c9798 name=SndSeq_AllocateTrack
// flags: -O4,s
#include "include/snd_seq_player_arm7.h"

// Claims the first free track of SNDi_Work and returns its number, or -1 when
// every track is in use.

#pragma thumb on

int SndSeq_AllocateTrack(void)
{
    int i;

    for (i = 0; i < SND_TRACK_NUM; i++) {
        if (!G_03805fbc[i].activeFlag) {
            G_03805fbc[i].activeFlag = TRUE;
            return i;
        }
    }
    return -1;
}
