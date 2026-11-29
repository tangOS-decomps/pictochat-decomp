// decomp: module=unk_autoload_0 addr=0x02322438 name=ButtonBar_IsItemPressed
#pragma optimize_for_size on
#include "include/button_bar.h"

extern BOOL TouchButton_WasTapped(const TouchButton *button, int id);
extern int Input_GetTrigger(int mask);

BOOL ButtonBar_IsItemPressed(int index)
{
    BOOL usable;
    BOOL tapped;
    int pressed;
    ButtonBarItem *item = &G_0238e11c.items[index];
    u32 itemFlag = G_0233a004[index];

    usable = (G_0238e11c.buttonsActive && (G_0238e11c.flags & itemFlag) && item->slideOffset == 0);
    tapped = TouchButton_WasTapped(&G_0238e11c.button, G_0233a00c[index].buttonId);
    pressed = Input_GetTrigger(G_0233a00c[index].keyMask);
    if (usable && (tapped || pressed)) {
        return TRUE;
    }
    return FALSE;
}
