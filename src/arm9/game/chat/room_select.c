// flags: -O4,p
#include "include/room_select.h"
#include "include/dialog.h"
#include "include/screen_transition.h"
#include "include/button_bar.h"
#include "include/chat_scene.h"
#include "include/nitro/gx/g2.h"
#include "include/TextLayoutEngine.h"
#include "include/comm_state.h"

void RoomSelect_OnWake(void)
{
    G_0239be54.state = 5;
    Dialog_RequestClose();
}

#pragma push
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
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL FUN_02324f84(void)
{
    return G_0239be54.state == ROOM_SELECT_STATE_1;
}
#pragma pop

extern void RoomSelect_HandleJoinResult(void);

void RoomSelect_HandleJoinResultStub(void)
{
    RoomSelect_HandleJoinResult();
}

void App_UpdateUi(void) {
    ButtonBar_Update();
    Dialog_Update();
    FUN_02325040();
}

#pragma push
#pragma optimize_for_size on

#define ROOM_RESULT_FULL 12
#define ROOM_RESULT_REJECTED 13
#define ROOM_RESULT_FAILED 14

extern void ButtonBar_SetItemString(int stringId, int index);
extern void ButtonBar_DisableItem1(void);

void RoomSelect_HandleJoinResult(void)
{
    u16 text[128];

    if (G_0239be54.state == ROOM_SELECT_STATE_FULL)
        return;
    if (G_0239be54.state == ROOM_SELECT_STATE_REJECTED)
        return;
    if (G_0239be54.state == ROOM_SELECT_STATE_FAILED)
        return;

    switch (Comm_GetState()) {
    case ROOM_RESULT_FULL:
        G_0239be54.state = ROOM_SELECT_STATE_FULL;
        Dialog_ShowString(0x33, DIALOG_TYPE_WAIT);
        ButtonBar_SetItemString(0x1b, 0);
        ButtonBar_DisableItem1();
        break;
    case ROOM_RESULT_REJECTED:
        G_0239be54.state = ROOM_SELECT_STATE_REJECTED;
        TextLayout_SetSpacing(text, *FUN_023260bc());
        Dialog_ShowText(0x34, 1, text);
        ButtonBar_SetItemString(0x1b, 0);
        ButtonBar_DisableItem1();
        break;
    case ROOM_RESULT_FAILED:
        G_0239be54.state = ROOM_SELECT_STATE_FAILED;
        Dialog_ShowString(0x35, DIALOG_TYPE_WAIT);
        ButtonBar_SetItemString(0x1b, 0);
        ButtonBar_DisableItem1();
        break;
    }
}
#pragma pop
