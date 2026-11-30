// decomp: module=arm7 addr=0x022c97cc name=SndSeq_SetTrackMute
// flags: -O4,s

// Mutes or unmutes a track. Muting can also release the notes already
// playing (mode 2) or release and free them at once (mode 3).
// NOTE: verify with --size 0x5a, not funcs.json's 0x52 - the boundary lands
// inside the last BL.
#include "include/snd_seq_player_arm7.h"

#pragma thumb on

enum {
    SND_SEQ_MUTE_OFF = 0,
    SND_SEQ_MUTE_NO_STOP = 1,
    SND_SEQ_MUTE_RELEASE = 2,
    SND_SEQ_MUTE_STOP = 3
};

void SndSeq_SetTrackMute(SNDTrack *track, SNDPlayer *player, int muteMode)
{
    switch (muteMode) {
    case SND_SEQ_MUTE_OFF:
        track->muteFlag = FALSE;
        break;
    case SND_SEQ_MUTE_NO_STOP:
        track->muteFlag = TRUE;
        break;
    case SND_SEQ_MUTE_RELEASE:
        track->muteFlag = TRUE;
        SndSeq_ReleaseTrackChannels(track, player, -1);
        break;
    case SND_SEQ_MUTE_STOP:
        track->muteFlag = TRUE;
        SndSeq_ReleaseTrackChannels(track, player, 127);
        SndSeq_FreeTrackChannels(track);
        break;
    }
}
