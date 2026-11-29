// decomp: module=unk_autoload_0 addr=0x02322420 name=ButtonBar_ItemHasString
#pragma optimize_for_size on
#include "include/button_bar.h"

BOOL ButtonBar_ItemHasString(int stringId, int index)
{
    if (stringId == G_0238e11c.items[index].stringId) {
        return TRUE;
    }
    return FALSE;
}
