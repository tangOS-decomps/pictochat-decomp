//cpp
// decomp: module=unk_autoload_0 addr=0x02327c9c name=ChatLog_CursorUp
// Move the chat log cursor one message older; a bump sound when the up button is held at the top.

#pragma thumb on
extern "C" {
extern int ChatLog_StepCursor(int, int);
extern void Sound_PlaySeq(int);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern int HitBoxTable_FindAt(int *, int, int);
extern int G_0233b4d8[];
void ChatLog_CursorUp(void)
{
    if (ChatLog_StepCursor(-8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == 1) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(G_0233b4d8, x, y) == 3) Sound_PlaySeq(0xf);
    }
}
}
