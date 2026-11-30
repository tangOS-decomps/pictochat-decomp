#ifndef SND_UTIL_H
#define SND_UTIL_H

// NitroSDK snd_util.c's tables, at their addresses in this ROM.

#include "include/nds/types.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef SDK_ARM9
// Decibel-square table: index 0..127 gives the level in 1/10 dB.
extern const s16 G_0233a354[];
#define SNDi_DecibelSquareTable G_0233a354
#endif

#ifdef __cplusplus
}
#endif

#endif // SND_UTIL_H
