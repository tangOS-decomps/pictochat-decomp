// decomp: module=unk_autoload_0 addr=0x023213e8 name=FUN_023213e8
#pragma optimize_for_size on
#include "include/touch_button.h"

extern int TouchButton_GetState(const TouchButton *button, int id);

int FUN_023213e8(const TouchButton *button, int id)
{
    switch (TouchButton_GetState(button, id)) {
    case TOUCH_BUTTON_PRESSED:
    case TOUCH_BUTTON_HELD_ON:
        return 3;
    case TOUCH_BUTTON_HELD_OFF:
        return 0xF;
    default:
        return 2;
    }
}
