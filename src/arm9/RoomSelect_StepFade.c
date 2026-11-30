// decomp: module=unk_autoload_0 addr=0x02324ab4 name=RoomSelect_StepFade
#include "include/room_select.h"
#include "include/screen_transition.h"
#include "include/button_bar.h"
#include "include/chat_scene.h"
#include "include/dialog.h"
#include "include/nitro/gx/g2.h"

#pragma optimize_for_size on

#define FADE_STEPS 16
#define BLEND_PLANE_OBJ 0x10
#define BLEND_PLANE_BGS 0x0F

BOOL RoomSelect_StepFade(void)
{
    int fadeIn;
    int fadeOut;

    if (G_0239be54.fadeStep < FADE_STEPS)
        G_0239be54.fadeStep++;

    fadeIn = Math_RatioFx4(G_0239be54.fadeStep, FADE_STEPS);
    fadeOut = Math_RemainingRatioFx4(G_0239be54.fadeStep, FADE_STEPS);
    G2x_SetBlendAlpha_((u32 *)&reg_G2S_DB_BLDCNT, BLEND_PLANE_OBJ, BLEND_PLANE_BGS, fadeOut, fadeIn);
    ButtonBar_Update();
    Dialog_Update();
    FUN_02325040();
    return G_0239be54.fadeStep == FADE_STEPS;
}
