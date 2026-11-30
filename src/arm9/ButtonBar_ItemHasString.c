#pragma optimize_for_size on
#include "include/button_bar.h"

BOOL ButtonBar_ItemHasString(int stringId, int index)
{
    if (stringId == G_0238e11c.items[index].stringId) {
        return TRUE;
    }
    return FALSE;
}
