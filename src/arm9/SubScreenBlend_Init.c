// decomp: module=unk_autoload_0 addr=0x023243e4 name=SubScreenBlend_Init
#include "include/screen_transition.h"

#pragma optimize_for_size on

extern void ChatScene_Init(void);
extern void Greeting_Show(void);
extern void ChatScene_UploadCanvasAndKeys(void);
extern void ChatLog_LoadVisibleRows(void);
extern void FUN_02326c9c(void);

void SubScreenBlend_Init(void)
{
    int fadeOut;
    int fadeIn;

    G_0239be50 = 0;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~DISPCNT_LAYER_MASK) | DISPCNT_LAYERS_BG0_BG3;
    fadeOut = Math_RemainingRatioFx4(G_0239be50, TRANSITION_HALF);
    fadeIn = Math_RatioFx4(G_0239be50, TRANSITION_HALF);
    G2x_SetBlendAlpha_(REG_DB_BLDCNT, BLEND_PLANE_BG0, BLEND_PLANE_BG3, fadeIn, fadeOut);
    ChatScene_Init();
    Greeting_Show();
    ChatScene_UploadCanvasAndKeys();
    ChatLog_LoadVisibleRows();
    FUN_02326c9c();
}
