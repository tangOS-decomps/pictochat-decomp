// flags: -O4,p
#include "include/screen_transition.h"
#include "include/chat_log.h"
#include "include/chat_scene.h"
#include "include/nitro/gx/g2.h"

#pragma push
#pragma optimize_for_size on

extern void ChatScene_Init(void);
extern void Greeting_Show(void);

void SubScreenBlend_Init(void)
{
    int fadeOut;
    int fadeIn;

    G_0239be50 = 0;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG3;
    fadeOut = Math_RemainingRatioFx4(G_0239be50, TRANSITION_HALF);
    fadeIn = Math_RatioFx4(G_0239be50, TRANSITION_HALF);
    G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_BG0, BLEND_PLANE_BG3, fadeIn, fadeOut);
    ChatScene_Init();
    Greeting_Show();
    ChatScene_UploadCanvasAndKeys();
    ChatLog_LoadVisibleRows();
    FUN_02326c9c();
}
#pragma pop

#pragma push
#pragma optimize_for_size on

extern void FUN_02326470(void);

BOOL SubScreenBlend_StepForward(void)
{
    int fadeOut;
    int fadeIn;

    if (G_0239be50 < TRANSITION_STEPS)
        G_0239be50++;

    if (G_0239be50 < TRANSITION_HALF) {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG3;
        fadeOut = Math_RemainingRatioFx4(G_0239be50, TRANSITION_HALF);
        fadeIn = Math_RatioFx4(G_0239be50, TRANSITION_HALF);
        G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_BG0, BLEND_PLANE_BG3, fadeIn, fadeOut);
    } else {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG1_BG2_OBJ;
        fadeOut = Math_RemainingRatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        fadeIn = Math_RatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_BG1_BG2_OBJ, BLEND_PLANE_BG0, fadeIn, fadeOut);
    }
    FUN_02326470();
    ChatScene_Update();
    FUN_02326c9c();
    return G_0239be50 == TRANSITION_STEPS;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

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
        G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_BG1_BG2_OBJ, BLEND_PLANE_BG0, fadeOut, fadeIn);
    } else {
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG3;
        fadeIn = Math_RatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        fadeOut = Math_RemainingRatioFx4(G_0239be50 - TRANSITION_HALF, TRANSITION_HALF);
        G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_BG0, BLEND_PLANE_BG3, fadeOut, fadeIn);
    }
    FUN_0232647c();
    ChatScene_Update();
    FUN_02326c9c();
    return G_0239be50 == TRANSITION_STEPS;
}
#pragma pop
