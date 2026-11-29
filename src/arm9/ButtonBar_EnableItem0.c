// decomp: module=unk_autoload_0 addr=0x023224c4 name=ButtonBar_EnableItem0
#pragma optimize_for_size on
#include "include/button_bar.h"

void ButtonBar_EnableItem0(void)
{
    if ((G_0238e11c.flags & BUTTON_BAR_ITEM0) == 0) {
        G_0238e11c.flags |= BUTTON_BAR_ITEM0;
        G_0238e11c.items[0].changing = TRUE;
    }
}
