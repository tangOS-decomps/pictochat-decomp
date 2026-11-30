// decomp: module=unk_autoload_0 addr=0x02327ce0 name=ChatLog_ScrollUp
// Scroll the chat log one message older; a bump sound when the up button is held at the top.
#pragma thumb on
#include "include/chat_log.h"
#include "include/chat_scene.h"
#include "include/input.h"
#include "include/sound.h"

void ChatLog_ScrollUp(void)
{
    if (ChatLog_StepCursor(-8, 1) != 0) {
        Sound_PlaySeq(0xc);
        return;
    }
    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(&G_0233b4d8, x, y) == 3) {
            Sound_PlaySeq(0xf);
        }
    }
}
