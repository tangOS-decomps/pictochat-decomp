#ifndef TOUCH_BUTTON_H
#define TOUCH_BUTTON_H

#include "include/game_common.h"
#include "include/hit_box.h"

#define TOUCH_BUTTON_NONE (-1)

typedef enum {
    TOUCH_BUTTON_PRESSED = 0,    /* touch went down on a button this frame */
    TOUCH_BUTTON_HELD_ON = 1,    /* still held, still on the button it started on */
    TOUCH_BUTTON_HELD_OFF = 2,   /* held or released somewhere else */
    TOUCH_BUTTON_RELEASED = 3    /* released on the button it started on */
} TouchButtonState;

/* Tracks which hit-area button a touch started on and where it is now. */
typedef struct {
    int pressed;    /* button the touch went down on, or TOUCH_BUTTON_NONE */
    int current;    /* button under the touch now */
    int state;      /* TouchButtonState, or -1 */
} TouchButton;

void TouchButton_Reset(TouchButton *button);
void TouchButton_Update(TouchButton *button, const HitBoxTable *hitAreas);
int TouchButton_GetState(const TouchButton *button, int id);
int TouchButton_GetPalette(const TouchButton *button, int id);
BOOL TouchButton_WasTapped(const TouchButton *button, int id);

#endif
