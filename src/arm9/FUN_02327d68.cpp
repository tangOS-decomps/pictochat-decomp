//cpp
// decomp: module=unk_autoload_0 addr=0x02327d68 name=FUN_02327d68

// Same shape as FUN_02327d24 with the second argument 1.

#pragma thumb on
extern "C" {
extern int ChatLog_StepCursor(int, int);
extern void Sound_PlaySeq(int);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern int HitBoxTable_FindAt(int *, int, int);
extern int G_0233b4d8[];
void FUN_02327d68(void)
{
    if (ChatLog_StepCursor(8, 1) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == 1) {
        int a = Input_GetTouchX();
        int b = Input_GetTouchY();
        if (HitBoxTable_FindAt(G_0233b4d8, a, b) == 4) Sound_PlaySeq(0xf);
    }
}
}
