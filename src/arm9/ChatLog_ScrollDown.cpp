//cpp
// decomp: module=unk_autoload_0 addr=0x02327d68 name=ChatLog_ScrollDown

#pragma thumb on
extern "C" {
extern int ChatLog_StepCursor(int, int);
extern void Sound_PlaySeq(int);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern int HitBoxTable_FindAt(int *, int, int);
extern int G_0233b4d8[];
void ChatLog_ScrollDown(void)
{
    if (ChatLog_StepCursor(8, 1) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == 1) {
        int x = Input_GetTouchX();
        int y = Input_GetTouchY();
        if (HitBoxTable_FindAt(G_0233b4d8, x, y) == 4) Sound_PlaySeq(0xf);
    }
}
}
