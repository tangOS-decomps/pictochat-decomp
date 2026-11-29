// decomp: module=unk_autoload_0 addr=0x02322104 name=Dialog_HandleYesNoInput
#pragma optimize_for_size on
#include "include/dialog.h"

#define PAD_BUTTON_A 0x0001
#define PAD_BUTTON_B 0x0002
#define PAD_KEY_RIGHT 0x0010
#define PAD_KEY_LEFT 0x0020

#define DIALOG_ANSWER_NONE (-1)
#define DIALOG_CHOICE_NO 0
#define DIALOG_CHOICE_YES 1
#define SEQ_CURSOR_MOVE 0x1d

extern const u8 G_0233b4c4[];

extern void TouchButton_Update(TouchButton *button, const void *hitAreas);
extern BOOL TouchButton_WasTapped(const TouchButton *button, int id);
extern int Input_GetTrigger(int mask);
extern void Sound_PlaySeq(int seq);

int Dialog_HandleYesNoInput(void)
{
    int answer = DIALOG_ANSWER_NONE;

    if (G_0238e028.type == DIALOG_TYPE_YES_NO && G_0238e028.phase == DIALOG_PHASE_SHOWN) {
        BOOL tappedYes = FALSE;
        BOOL tappedNo = FALSE;

        TouchButton_Update(&G_0238e028.button, G_0233b4c4);
        if (TouchButton_WasTapped(&G_0238e028.button, DIALOG_CHOICE_YES)) {
            tappedYes = TRUE;
            G_0238e028.targetXIndex = DIALOG_CHOICE_YES;
        } else if (TouchButton_WasTapped(&G_0238e028.button, DIALOG_CHOICE_NO)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_NO;
            tappedNo = TRUE;
        }

        if (Input_GetTrigger(PAD_KEY_LEFT)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_NO;
            Sound_PlaySeq(SEQ_CURSOR_MOVE);
        } else if (Input_GetTrigger(PAD_KEY_RIGHT)) {
            G_0238e028.targetXIndex = DIALOG_CHOICE_YES;
            Sound_PlaySeq(SEQ_CURSOR_MOVE);
        } else if (Input_GetTrigger(PAD_BUTTON_A) || tappedYes) {
            answer = G_0238e028.targetXIndex;
        } else if (Input_GetTrigger(PAD_BUTTON_B) || tappedNo) {
            answer = DIALOG_CHOICE_NO;
        }
    }
    return answer;
}
