#ifndef SCREEN_FADE_H
#define SCREEN_FADE_H

#include "include/game_common.h"

typedef enum {
    FADE_NONE = -1,
    FADE_FROM_WHITE = 0,
    FADE_TO_WHITE = 1
} FadeMode;

typedef struct {
    s32 mode;
    s32 duration;
} FadeSettings;

/* Palette entry cycling plus the fade timer. */
typedef struct {
    u32 unk_0;
    s32 skipPaletteNumber;
    s32 frameCounter;
    s32 paletteNumber;
    u32 unk_10;
    s32 fadeTimer;
} ColorCycleState;

extern FadeSettings G_0233ae40;
extern ColorCycleState G_0238ede0;

#define REG_MASTER_BRIGHT     ((vu16 *)0x0400006C)
#define REG_MASTER_BRIGHT_SUB ((vu16 *)0x0400106C)

#ifdef __cplusplus
extern "C" {
#endif
void GXx_SetMasterBrightness_(vu16 *reg, int brightness);
int FUN_02334564(char *buffer, const char *format, ...);
void ColorCycle_LoadColor(int paletteNumber);
#ifdef __cplusplus
}
#endif

#endif
