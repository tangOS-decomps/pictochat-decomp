// decomp: module=unk_autoload_0 addr=0x02321328 name=TouchButton_Update
#pragma optimize_for_size on
#include "include/touch_button.h"
#include "include/input.h"

extern u16 Input_GetTouchX(void);
extern u16 Input_GetTouchY(void);
extern TouchState Input_GetTouchState(void);
extern int HitBoxTable_FindAt(const void *hitAreas, int x, int y);
extern void TouchButton_Reset(TouchButton *button);

void TouchButton_Update(TouchButton *button, const void *hitAreas)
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
