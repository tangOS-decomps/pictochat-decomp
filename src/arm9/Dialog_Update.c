// decomp: module=unk_autoload_0 addr=0x02322004 name=Dialog_Update
#pragma optimize_for_size on
#include "include/dialog.h"

#define DIALOG_SLIDE_FRAMES 15
#define DIALOG_X_STEP 16
#define DIALOG_HEIGHT 0x78
#define DIALOG_HEIGHT_YES_NO 0x90
#define DIALOG_TIMED_FRAMES 180
#define DIALOG_MIN_SHOWN_FRAMES 30

extern const u16 G_0233a000[];

extern void ButtonBar_Activate(void);
extern void ButtonBar_Deactivate(void);
extern void Dialog_Reset(void);

void Dialog_Update(void)
{
    int height;

    if (G_0238e028.x < G_0233a000[G_0238e028.targetXIndex]) {
        G_0238e028.x += DIALOG_X_STEP;
    } else if (G_0238e028.x > G_0233a000[G_0238e028.targetXIndex]) {
        G_0238e028.x -= DIALOG_X_STEP;
    }

    if (G_0238e028.stringId < 0) {
        return;
    }
    if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
        height = DIALOG_HEIGHT_YES_NO;
    } else {
        height = DIALOG_HEIGHT;
    }

    switch (G_0238e028.phase) {
    case DIALOG_PHASE_OPENING:
        if (++G_0238e028.timer <= DIALOG_SLIDE_FRAMES) {
            G_0238e028.y = height * (DIALOG_SLIDE_FRAMES - G_0238e028.timer) / DIALOG_SLIDE_FRAMES;
        } else {
            if (G_0238e028.type == DIALOG_TYPE_WAIT) {
                ButtonBar_Activate();
            }
            G_0238e028.timer = 0;
            G_0238e028.phase = DIALOG_PHASE_SHOWN;
        }
        break;
    case DIALOG_PHASE_SHOWN:
        if (G_0238e028.type == DIALOG_TYPE_TIMED) {
            if (++G_0238e028.timer > DIALOG_TIMED_FRAMES) {
                G_0238e028.timer = 0;
                G_0238e028.phase = DIALOG_PHASE_CLOSING;
            }
        } else if (G_0238e028.type == DIALOG_TYPE_WAIT) {
            G_0238e028.timer++;
            if (G_0238e028.closeRequested) {
                ButtonBar_Deactivate();
                if (G_0238e028.timer > DIALOG_MIN_SHOWN_FRAMES) {
                    G_0238e028.timer = 0;
                    G_0238e028.phase = DIALOG_PHASE_CLOSING;
                }
            }
        } else if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
            if (++G_0238e028.timer > DIALOG_MIN_SHOWN_FRAMES && G_0238e028.closeRequested) {
                G_0238e028.timer = 0;
                G_0238e028.phase = DIALOG_PHASE_CLOSING;
            }
        }
        break;
    case DIALOG_PHASE_CLOSING:
        if (++G_0238e028.timer <= DIALOG_SLIDE_FRAMES) {
            G_0238e028.y = height - height * (DIALOG_SLIDE_FRAMES - G_0238e028.timer) / DIALOG_SLIDE_FRAMES;
        } else {
            ButtonBar_Activate();
            Dialog_Reset();
        }
        break;
    }
}
