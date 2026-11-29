// decomp: module=unk_autoload_0 addr=0x023224b4 name=ButtonBar_Hide
#pragma optimize_for_size on
#include "include/button_bar.h"

void ButtonBar_Hide(void)
{
    G_0238e11c.flags &= ~BUTTON_BAR_SHOWN;
}
