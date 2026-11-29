//cpp
// decomp: module=unk_autoload_0 addr=0x02327c9c name=FUN_02327c9c

// Advances the -8 state machine, reporting fault 0xc on failure; when the mode
// is 1 it feeds the two current coordinates to FUN_0232e004 and reports fault
// 0xf if that returns 3.

#pragma thumb on
extern "C" {
extern int ChatLog_StepCursor(int, int);
extern void Sound_PlaySeq(int);
extern int Input_GetTouchState(void);
extern int Input_GetTouchX(void);
extern int Input_GetTouchY(void);
extern int FUN_0232e004(int *, int, int);
extern int G_0233b4d8[];
void FUN_02327c9c(void)
{
    if (ChatLog_StepCursor(-8, 0) != 0) { Sound_PlaySeq(0xc); return; }
    if (Input_GetTouchState() == 1) {
        int a = Input_GetTouchX();
        int b = Input_GetTouchY();
        if (FUN_0232e004(G_0233b4d8, a, b) == 3) Sound_PlaySeq(0xf);
    }
}
}
