// decomp: module=unk_autoload_0 addr=0x02321df4 name=Dialog_Reset
#pragma optimize_for_size on
#include "include/dialog.h"

extern void TouchButton_Reset(TouchButton *button);

void Dialog_Reset(void)
{
    Dialog *dialog = &G_0238e028;

    dialog->y = 0x90;
    dialog->stringId = DIALOG_STRING_NONE;
    dialog->messageOffsetY = 0;
    dialog->buttonOffsetY = 0;
    dialog->x = 0;
    dialog->timer = 0;
    dialog->type = DIALOG_TYPE_TIMED;
    dialog->phase = DIALOG_PHASE_OPENING;
    dialog->targetXIndex = 0;
    dialog->closeRequested = FALSE;
    TouchButton_Reset(&dialog->button);
}
