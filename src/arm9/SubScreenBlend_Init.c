// decomp: module=unk_autoload_0 addr=0x023243e4 name=SubScreenBlend_Init
#include "include/screen_transition.h"
#include "include/chat_log.h"
#include "include/chat_scene.h"
#include "include/nitro/gx/g2.h"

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
