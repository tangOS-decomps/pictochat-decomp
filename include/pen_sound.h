#ifndef PEN_SOUND_H
#define PEN_SOUND_H

#include "include/game_common.h"

/* The scratching sound played while the pen moves on the canvas. */
typedef struct {
    u32 handle;         /* sound handle */
    s32 frames;         /* 0x04: frames since the stroke started */
    s32 gain;           /* 0x08: per-tool volume factor */
    s32 volume;         /* 0x0c: smoothed volume */
    s32 targetVolume;   /* 0x10 */
} PenSound;

extern PenSound G_0239fe38;
/* The same object; the sound calls reach it through a second symbol. */
extern PenSound PenSound_0239fe38;

void FUN_0232fdec(PenSound *sound, int player, int seq);
void FUN_0232e9b8(PenSound *sound, int pitch, int unk);
void FUN_0232e9ec(PenSound *sound, int trackMask, int volume);

#endif
