// decomp: module=unk_autoload_0 addr=0x023224fc name=ButtonBar_DisableItem1
#pragma optimize_for_size on
#include "include/button_bar.h"

void ButtonBar_DisableItem1(void)
{
    if ((G_0238e11c.flags & BUTTON_BAR_ITEM1) != 0) {
        G_0238e11c.flags &= ~BUTTON_BAR_ITEM1;
        G_0238e11c.items[1].changing = TRUE;
    }
}
