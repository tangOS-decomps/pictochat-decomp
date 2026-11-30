// flags: -O4,p
#include "include/chat_log.h"
#include "include/chat_scene.h"
#include "include/input.h"
#include "include/sound.h"

#pragma push
// Move the chat log cursor one message older; a bump sound when the up button is held at the top.

#pragma thumb on

void ChatLog_CursorUp(void)
{
    if (ChatLog_StepCursor(-8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(&G_0233b4d8, x, y) == 3) Sound_PlaySeq(0xf);
    }
}
#pragma pop

#pragma push
// Scroll the chat log one message older; a bump sound when the up button is held at the top.
#pragma thumb on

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
#pragma pop

#pragma push
// Move the chat log cursor one message newer; a bump sound when the down button is held at the bottom.

#pragma thumb on

void ChatLog_CursorDown(void)
{
    if (ChatLog_StepCursor(8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(&G_0233b4d8, x, y) == 4) Sound_PlaySeq(0xf);
    }
}
#pragma pop

#pragma push
// Scroll the chat log one message newer; a bump sound when the down button is held at the bottom.

#pragma thumb on

void ChatLog_ScrollDown(void)
{
    if (ChatLog_StepCursor(8, 1) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(&G_0233b4d8, x, y) == 4) Sound_PlaySeq(0xf);
    }
}
#pragma pop
