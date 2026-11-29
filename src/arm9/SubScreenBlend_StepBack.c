// decomp: module=unk_autoload_0 addr=0x023244f4 name=SubScreenBlend_StepBack
#include "include/screen_transition.h"

#pragma optimize_for_size on

extern void FUN_0232647c(void);
extern void ChatScene_Update(void);
extern void FUN_02326c9c(void);

BOOL SubScreenBlend_StepBack(void)
{
    int fadeIn;
    int fadeOut;

    if (G_0239be50 < TRANSITION_STEPS)
        G_0239be50++;

    if (G_0239be50 < TRANSITION_HALF) {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG1_BG2_OBJ;
        fadeIn = Math_RatioFx4(G_0239be50, TRANSITION_HALF);
        fadeOut = Math_RemainingRatioFx4(G_0239be50, TRANSITION_HALF);
        G2x_SetBlendAlpha_(REG_DB_BLDCNT, BLEND_PLANE_BG1_BG2_OBJ, BLEND_PLANE_BG0, fadeOut, fadeIn);
    } else {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG3;
        fadeIn = Math_RatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        fadeOut = Math_RemainingRatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        G2x_SetBlendAlpha_(REG_DB_BLDCNT, BLEND_PLANE_BG0, BLEND_PLANE_BG3, fadeOut, fadeIn);
    }
    FUN_0232647c();
    ChatScene_Update();
    FUN_02326c9c();
    return G_0239be50 == TRANSITION_STEPS;
}
