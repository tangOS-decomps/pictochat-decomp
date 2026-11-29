// decomp: module=unk_autoload_0 addr=0x023221d4 name=ButtonBar_Init
#pragma optimize_for_size on
#include "include/button_bar.h"

extern void TouchButton_Reset(TouchButton *button);

void ButtonBar_Init(int stringId0, int stringId1, u32 flags)
{
    int i;

    for (i = 0; i < BUTTON_BAR_ITEM_COUNT; i++) {
        ButtonBarItem *item = &G_0238e11c.items[i];

        item->pendingStringId = BUTTON_BAR_STRING_NONE;
        item->changing = FALSE;
        if (G_0233a004[i] & flags) {
            item->enabled = TRUE;
            item->slideOffset = 0;
        } else {
            item->enabled = FALSE;
            item->slideOffset = BUTTON_BAR_HIDDEN_OFFSET;
        }
    }
    G_0238e11c.items[0].stringId = stringId0;
    G_0238e11c.items[1].stringId = stringId1;
    G_0238e11c.flags = flags;
    if (flags & BUTTON_BAR_SHOWN) {
        G_0238e11c.slideOffset = 0;
    } else {
        G_0238e11c.slideOffset = BUTTON_BAR_HIDDEN_OFFSET;
    }
    G_0238e11c.buttonsActive = TRUE;
    TouchButton_Reset(&G_0238e11c.button);
}
