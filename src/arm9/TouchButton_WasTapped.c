// decomp: module=unk_autoload_0 addr=0x023213c4 name=TouchButton_WasTapped
#pragma optimize_for_size on
#include "include/touch_button.h"

BOOL TouchButton_WasTapped(const TouchButton *button, int id)
{
    if (button->state == TOUCH_BUTTON_RELEASED && button->current == id) {
        return TRUE;
    }
    return FALSE;
}
