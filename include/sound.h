#ifndef SOUND_H
#define SOUND_H

#include "include/game_common.h"

#define SOUND_PLAYER_COUNT 16

typedef enum {
    SOUND_STATE_NONE = 0,
    SOUND_STATE_IDLE_WATCH = 1,
    SOUND_STATE_2 = 2
} SoundState;

typedef struct {
    u32 handle;         /* sequence handle, set up by NNS_SndHandleInit */
    u32 idleFrames;
    SoundState state;
} SoundContext;

extern SoundContext G_0236b73c;

#endif
