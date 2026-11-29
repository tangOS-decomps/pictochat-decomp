#ifndef SCREEN_TRANSITION_H
#define SCREEN_TRANSITION_H

#include "include/game_common.h"

#define TRANSITION_STEPS 16
#define TRANSITION_HALF  8

#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BLDCNT  ((vu16 *)0x04001050)
#define DISPCNT_LAYER_MASK 0x1F00
#define DISPCNT_LAYERS_BG0_BG3 0x0900
#define DISPCNT_LAYERS_BG0_BG1_BG2_OBJ 0x1700

#define BLEND_PLANE_BG0 0x01
#define BLEND_PLANE_BG3 0x08
#define BLEND_PLANE_BG1_BG2_OBJ 0x16

extern s32 G_0239be50;

#ifdef __cplusplus
extern "C" {
#endif
u16 Math_RatioFx4(int numerator, int denominator);
u16 Math_RemainingRatioFx4(int value, int total);
void G2x_SetBlendAlpha_(vu16 *reg, int plane1, int plane2, int ev1, int ev2);
#ifdef __cplusplus
}
#endif

#endif
