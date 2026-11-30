// flags: -O4,p
#include "include/button_bar.h"
#include "include/oam_buffer.h"
#include "include/sprite_anim.h"
#include "include/text_sprite.h"
#include "include/repeat_timer.h"

#pragma push
#pragma optimize_for_size on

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
#pragma pop

#pragma push
#pragma optimize_for_size on

#define BUTTON_PALETTE_INACTIVE 2

enum ButtonBarFrame {
    BUTTON_BAR_FRAME_TOP,
    BUTTON_BAR_FRAME_BOTTOM
};

extern u8 G_02349a1c[];
extern SpriteAnim G_0233b574;

void ButtonBar_Draw(void)
{
    OamBuffer *buf = Oam_GetSubBuffer();
    int i;

    for (i = 0; i < BUTTON_BAR_ITEM_COUNT; i++) {
        ButtonBarItem *item = &G_0238e11c.items[i];

        if (item->enabled && item->slideOffset != BUTTON_BAR_HIDDEN_OFFSET) {
            int y = G_0238e11c.slideOffset + item->slideOffset;
            int palette;

            if (G_0238e11c.buttonsActive) {
                palette = TouchButton_GetPalette(&G_0238e11c.button, G_0233a00c[i].buttonId);
            } else {
                palette = BUTTON_PALETTE_INACTIVE;
            }
            FUN_023210c8(&item->label, 0, y, 0, 0);
            OamBuffer_AddSpriteAtWithPalette(buf, G_02349a1c, &G_0233b574, G_0233a00c[i].frame, 0, y, palette);
        }
    }
    OamBuffer_AddSpriteAt(buf, G_02349a1c, &G_0233b574, BUTTON_BAR_FRAME_TOP, 0, -G_0238e11c.slideOffset);
    OamBuffer_AddSpriteAt(buf, G_02349a1c, &G_0233b574, BUTTON_BAR_FRAME_BOTTOM, 0, G_0238e11c.slideOffset);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

extern const HitBoxTable G_0233b4b0;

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
    TouchButton_Update(&G_0238e11c.button, &G_0233b4b0);
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_SetItemString(int stringId, int index)
{
    if (stringId != G_0238e11c.items[index].stringId
        || G_0238e11c.items[index].pendingStringId != BUTTON_BAR_STRING_NONE) {
        G_0238e11c.items[index].pendingStringId = stringId;
        G_0238e11c.items[index].changing = TRUE;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

BOOL ButtonBar_ItemHasString(int stringId, int index)
{
    if (stringId == G_0238e11c.items[index].stringId) {
        return TRUE;
    }
    return FALSE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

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
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_Show(void)
{
    G_0238e11c.flags |= BUTTON_BAR_SHOWN;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_Hide(void)
{
    G_0238e11c.flags &= ~BUTTON_BAR_SHOWN;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_EnableItem0(void)
{
    if ((G_0238e11c.flags & BUTTON_BAR_ITEM0) == 0) {
        G_0238e11c.flags |= BUTTON_BAR_ITEM0;
        G_0238e11c.items[0].changing = TRUE;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_EnableItem1(void)
{
    if ((G_0238e11c.flags & BUTTON_BAR_ITEM1) == 0) {
        G_0238e11c.flags |= BUTTON_BAR_ITEM1;
        G_0238e11c.items[1].changing = TRUE;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_DisableItem1(void)
{
    if ((G_0238e11c.flags & BUTTON_BAR_ITEM1) != 0) {
        G_0238e11c.flags &= ~BUTTON_BAR_ITEM1;
        G_0238e11c.items[1].changing = TRUE;
    }
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_Activate(void)
{
    G_0238e11c.buttonsActive = TRUE;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void ButtonBar_Deactivate(void)
{
    G_0238e11c.buttonsActive = FALSE;
}
#pragma pop
