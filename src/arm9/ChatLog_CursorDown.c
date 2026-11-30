// decomp: module=unk_autoload_0 addr=0x02327d24 name=ChatLog_CursorDown
// Move the chat log cursor one message newer; a bump sound when the down button is held at the bottom.

#pragma thumb on
#include "include/chat_log.h"
#include "include/chat_scene.h"
#include "include/input.h"
#include "include/sound.h"

void ChatLog_CursorDown(void)
{
    if (ChatLog_StepCursor(8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(&G_0233b4d8, x, y) == 4) Sound_PlaySeq(0xf);
    }
}
