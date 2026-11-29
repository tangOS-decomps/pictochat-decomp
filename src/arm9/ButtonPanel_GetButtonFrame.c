// decomp: module=unk_autoload_0 addr=0x02327e20 name=ButtonPanel_GetButtonFrame
#include "include/game_common.h"

#pragma thumb on
#pragma optimize_for_size on

#define BUTTON_NONE (-1)

typedef struct {
    u8 unk_0[0x20];
    s32 heldButton;     /* 0x20: button the current touch started on */
} ButtonPanelState;

extern ButtonPanelState G_0239fe68;
extern u8 G_0233b4d8[];

u16 Input_IsTouching(void);
u16 Input_GetTouchX(void);
u16 Input_GetTouchY(void);
int HitBoxTable_FindAt(const void *layout, int x, int y);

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
        if (button == HitBoxTable_FindAt(G_0233b4d8, x, Input_GetTouchY())) {
            return pressed;
        }
        if (G_0239fe68.heldButton == button) {
            return slidOff;
        }
    }
    return normal;
}
