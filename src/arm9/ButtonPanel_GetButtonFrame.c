// decomp: module=unk_autoload_0 addr=0x02327e20 name=ButtonPanel_GetButtonFrame
#include "include/chat_scene.h"
#include "include/input.h"

#pragma thumb on
#pragma optimize_for_size on

#define BUTTON_NONE (-1)

/*
 * Picks the sprite frame for a panel button: pressed while the touch that started
 * on it is still over it, "held elsewhere" while that touch has slid off it, normal
 * otherwise. A selected button uses the frames shifted by one.
 */
int ButtonPanel_GetButtonFrame(int button, BOOL selected)
{
    int normal;
    int pressed;
    int slidOff;
    int x;

    if (selected) {
        normal = 6;
        pressed = 7;
        slidOff = 0;
    } else {
        normal = 0;
        pressed = 6;
        slidOff = 7;
    }

    if (Input_IsTouching() && G_0239fe68.heldButton != BUTTON_NONE) {
        x = Input_GetTouchX();
        if (button == HitBoxTable_FindAt(&G_0233b4d8, x, Input_GetTouchY())) {
            return pressed;
        }
        if (G_0239fe68.heldButton == button) {
            return slidOff;
        }
    }
    return normal;
}
