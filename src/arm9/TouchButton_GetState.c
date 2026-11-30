#pragma optimize_for_size on
#include "include/touch_button.h"

int TouchButton_GetState(const TouchButton *button, int id)
{
    int state = -1;

    if (button->pressed == id) {
        state = button->state;
    }
    return state;
}
