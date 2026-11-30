#ifndef SOUND_H
#define SOUND_H

#include "include/game_common.h"
#include "include/nns_snd.h"
#include "include/nns_sndarc.h"

#define SOUND_PLAYER_COUNT 16

typedef enum {
    SOUND_STATE_NONE = 0,
    SOUND_STATE_IDLE_WATCH = 1,
    SOUND_STATE_2 = 2
} SoundState;

typedef struct {
    NNSSndHandle handle;    /* sequence handle, set up by NNS_SndHandleInit */
    u32 idleFrames;
    SoundState state;
} SoundContext;

extern SoundContext G_0236b73c;

#define SOUND_EFFECT_BUFFER_SIZE 0x1000

extern u8 G_0236b7e0[SOUND_EFFECT_BUFFER_SIZE];  /* capture buffer for SndEffect */
extern NNSSndArc G_0236b748;                    /* the sound archive */
extern u8 G_0233ff64[];                         /* the SDAT it is opened on, embedded in the ROM */

void Sound_PlaySeq(int seq);

void Sound_Main(void);

#endif
