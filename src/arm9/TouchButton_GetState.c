// decomp: module=unk_autoload_0 addr=0x023213d8 name=TouchButton_GetState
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
