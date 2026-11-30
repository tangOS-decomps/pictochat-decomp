#pragma optimize_for_size on
#include "include/touch_button.h"

BOOL TouchButton_WasTapped(const TouchButton *button, int id)
{
    if (button->state == TOUCH_BUTTON_RELEASED && button->current == id) {
        return TRUE;
    }
    return FALSE;
}
