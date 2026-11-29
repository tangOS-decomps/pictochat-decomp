// decomp: module=unk_autoload_0 addr=0x0232234c name=ButtonBar_Update
#pragma optimize_for_size on
#include "include/button_bar.h"

extern const u8 G_0233b4b0[];

extern void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId);
extern void TouchButton_Update(TouchButton *button, const void *hitAreas);

void ButtonBar_Update(void)
{
    int i;

    if (G_0238e11c.flags & BUTTON_BAR_SHOWN) {
        if (G_0238e11c.slideOffset != 0) {
            G_0238e11c.slideOffset -= BUTTON_BAR_SLIDE_STEP;
        }
    } else if (G_0238e11c.slideOffset != BUTTON_BAR_HIDDEN_OFFSET) {
        G_0238e11c.slideOffset += BUTTON_BAR_SLIDE_STEP;
    }

    for (i = 0; i < BUTTON_BAR_ITEM_COUNT; i++) {
        ButtonBarItem *item = &G_0238e11c.items[i];

        if (item->changing) {
            if (item->slideOffset != BUTTON_BAR_HIDDEN_OFFSET) {
                item->slideOffset += BUTTON_BAR_SLIDE_STEP;
            } else {
                int pending;

                item->enabled = (G_0233a004[i] & G_0238e11c.flags) ? TRUE : FALSE;
                pending = item->pendingStringId;

                if (pending != BUTTON_BAR_STRING_NONE) {
                    item->stringId = pending;
                    TextSprite_SetString(&item->label, G_0233b80c, pending);
                    item->pendingStringId = BUTTON_BAR_STRING_NONE;
                }
                item->changing = FALSE;
            }
        } else if (item->slideOffset != 0) {
            item->slideOffset -= BUTTON_BAR_SLIDE_STEP;
        }
    }
    TouchButton_Update(&G_0238e11c.button, G_0233b4b0);
}
