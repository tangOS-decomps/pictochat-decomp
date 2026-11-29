//cpp
// decomp: module=unk_autoload_0 addr=0x02327d24 name=FUN_02327d24

// The FUN_02327c9c shape driving the +8 state machine instead of -8.

#pragma thumb on
extern "C" {
extern int ChatLog_StepCursor(int, int);
extern void Sound_PlaySeq(int);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern int HitBoxTable_FindAt(int *, int, int);
extern int G_0233b4d8[];
void FUN_02327d24(void)
{
    if (ChatLog_StepCursor(8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == 1) {
        int a = Input_GetTouchX();
        int b = Input_GetTouchY();
        if (HitBoxTable_FindAt(G_0233b4d8, a, b) == 4) Sound_PlaySeq(0xf);
    }
}
}
