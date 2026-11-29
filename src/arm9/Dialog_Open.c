// decomp: module=unk_autoload_0 addr=0x02321f74 name=Dialog_Open
#pragma optimize_for_size on
#include "include/dialog.h"

extern void ButtonBar_Deactivate(void);
extern void Dialog_Reset(void);

void Dialog_Open(int stringId, DialogType type)
{
    ButtonBar_Deactivate();
    Dialog_Reset();
    G_0238e028.stringId = stringId;
    G_0238e028.type = type;
    if (type == DIALOG_TYPE_YES_NO) {
        G_0238e028.messageOffsetY = -14;
        G_0238e028.buttonOffsetY = 8;
    }
}
