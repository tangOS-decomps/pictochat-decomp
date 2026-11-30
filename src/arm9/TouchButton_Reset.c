#pragma optimize_for_size on
#include "include/touch_button.h"

void TouchButton_Reset(TouchButton *button)
{
    button->pressed = TOUCH_BUTTON_NONE;
    button->current = TOUCH_BUTTON_NONE;
    button->state = -1;
}
