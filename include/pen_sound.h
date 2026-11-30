#ifndef PEN_SOUND_H
#define PEN_SOUND_H

#include "include/game_common.h"
#include "include/nns_snd.h"
#include "include/nns_sndarc.h"

/* The scratching sound played while the pen moves on the canvas. */
typedef struct {
    NNSSndHandle handle;    /* 0x00 */
    s32 frames;         /* 0x04: frames since the stroke started */
    s32 gain;           /* 0x08: per-tool factor on the pitch bend */
    s32 pitch;          /* 0x0c: smoothed track pitch */
    s32 targetPitch;    /* 0x10 */
} PenSound;

extern PenSound G_0239fe38;
/* The same object; the sound calls reach it through a second symbol. */
extern PenSound PenSound_0239fe38;

void PenSound_Start(int seq);
void PenSound_Stop(void);
void PenSound_Update(int speed);

#endif
