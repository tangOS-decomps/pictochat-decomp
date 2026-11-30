// decomp: module=unk_autoload_0 addr=0x02324fb0 name=RoomSelect_HandleJoinResult
#include "include/room_select.h"
#include "include/chat_scene.h"
#include "include/TextLayoutEngine.h"
#include "include/comm_state.h"
#include "include/dialog.h"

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
