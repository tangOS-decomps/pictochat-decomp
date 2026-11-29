// decomp: module=unk_autoload_0 addr=0x023223f0 name=ButtonBar_SetItemString
#pragma optimize_for_size on
#include "include/button_bar.h"

void ButtonBar_SetItemString(int stringId, int index)
{
    if (stringId != G_0238e11c.items[index].stringId
        || G_0238e11c.items[index].pendingStringId != BUTTON_BAR_STRING_NONE) {
        G_0238e11c.items[index].pendingStringId = stringId;
        G_0238e11c.items[index].changing = TRUE;
    }
}
