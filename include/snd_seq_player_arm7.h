// The ARM7 sequence players and tracks (SNDi_Work.player at 0x03805d7c and
// SNDi_Work.track at 0x03805fbc) and the shared work block the driver reports
// into. The structs are in include/nitro/snd/common/.
#ifndef SND_SEQ_PLAYER_ARM7_H
#define SND_SEQ_PLAYER_ARM7_H

#include "include/nitro/snd/snd.h"

extern SNDPlayer G_03805d7c[SND_PLAYER_NUM];    // SNDi_Work.player
extern SNDTrack G_03805fbc[SND_TRACK_NUM];      // SNDi_Work.track
extern SNDSharedWork *G_03805838;               // SNDi_SharedWork

// seq.c statics, here with symbols of their own.
int SndSeq_AllocateTrack(void);
SNDTrack *SndSeq_GetPlayerTrack(const SNDPlayer *player, int trackNo);
void SndSeq_ClosePlayerTrack(SNDPlayer *player, int trackNo);
void SndSeq_StopPlayer(SNDPlayer *player);
void SndSeq_InitTrack(SNDTrack *track);
void SndSeq_SetTrackMute(SNDTrack *track, SNDPlayer *player, int muteMode);
void SndSeq_UpdateTrackChannels(SNDTrack *track, const SNDPlayer *player, int release);
void SndSeq_ReleaseTrackChannels(SNDTrack *track, const SNDPlayer *player, int release);
void SndSeq_FreeTrackChannels(SNDTrack *track);
void SndSeq_ChannelCallback(SNDExChannel *chp, int status, void *userData);
vs16 *SndSeq_GetVariablePtr(const SNDPlayer *player, int varNo);

#endif
