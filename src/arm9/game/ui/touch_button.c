// flags: -O4,p
#include "include/touch_button.h"
#include "include/input.h"
#include "include/hit_box.h"

#pragma push
#pragma optimize_for_size on

void TouchButton_Reset(TouchButton *button)
{
    button->pressed = TOUCH_BUTTON_NONE;
    button->current = TOUCH_BUTTON_NONE;
    button->state = -1;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void TouchButton_Update(TouchButton *button, const HitBoxTable *hitAreas)
{
    int x = Input_GetTouchX();
    int y = Input_GetTouchY();

    if (Input_GetTouchState() == TOUCH_STATE_PRESSED) {
        int hit = HitBoxTable_FindAt(hitAreas, x, y);
        int state;

        button->current = hit;
        button->pressed = hit;
        state = -1;
        if (hit != TOUCH_BUTTON_NONE) {
            state = TOUCH_BUTTON_PRESSED;
        }
        button->state = state;
        return;
    }
    if (button->pressed != TOUCH_BUTTON_NONE && Input_GetTouchState() == TOUCH_STATE_HELD) {
        button->current = HitBoxTable_FindAt(hitAreas, x, y);
        button->state = button->pressed == button->current ? TOUCH_BUTTON_HELD_ON : TOUCH_BUTTON_HELD_OFF;
        return;
    }
    if (button->pressed != TOUCH_BUTTON_NONE && Input_GetTouchState() == TOUCH_STATE_RELEASED) {
        button->current = HitBoxTable_FindAt(hitAreas, x, y);
        button->state = button->pressed == button->current ? TOUCH_BUTTON_RELEASED : TOUCH_BUTTON_HELD_OFF;
        return;
    }
    TouchButton_Reset(button);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL TouchButton_WasTapped(const TouchButton *button, int id)
{
    if (button->state == TOUCH_BUTTON_RELEASED && button->current == id) {
        return TRUE;
    }
    return FALSE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int TouchButton_GetState(const TouchButton *button, int id)
{
    int state = -1;

    if (button->pressed == id) {
        state = button->state;
    }
    return state;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

int TouchButton_GetPalette(const TouchButton *button, int id)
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
#pragma pop
