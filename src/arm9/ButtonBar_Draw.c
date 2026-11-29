// decomp: module=unk_autoload_0 addr=0x0232228c name=ButtonBar_Draw
#pragma optimize_for_size on
#include "include/button_bar.h"
#include "include/oam_buffer.h"
#include "include/sprite_anim.h"

#define BUTTON_PALETTE_INACTIVE 2

enum ButtonBarFrame {
    BUTTON_BAR_FRAME_TOP,
    BUTTON_BAR_FRAME_BOTTOM
};

extern u8 G_02349a1c[];
extern SpriteAnim G_0233b574;

extern OamBuffer *Oam_GetSubBuffer(void);
extern void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y);
extern void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette);
extern void FUN_023210c8(TextSprite *sprite, int x, int y, int priority, int objMode);
extern int TouchButton_GetPalette(const TouchButton *button, int id);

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
