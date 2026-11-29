// decomp: module=unk_autoload_0 addr=0x02321e70 name=Dialog_Draw
#pragma optimize_for_size on
#include "include/dialog.h"
#include "include/oam_buffer.h"
#include "include/sprite_anim.h"

#define DIALOG_LABELS_VISIBLE_Y 0x4c

enum DialogFrame {
    DIALOG_FRAME_BOX,
    DIALOG_FRAME_BOX_BOTTOM,
    DIALOG_FRAME_YES,
    DIALOG_FRAME_NO,
    DIALOG_FRAME_BUTTONS
};

extern u8 G_02349a1c[];
extern SpriteAnim G_0233b59c;

extern OamBuffer *Oam_GetSubBuffer(void);
extern void OamBuffer_AddSpriteAt(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y);
extern void OamBuffer_AddSpriteAtWithPalette(OamBuffer *buf, void *sprite, SpriteAnim *anim, int frameNo, int x, int y, int palette);
extern void FUN_023210c8(TextSprite *sprite, int x, int y, int priority, int objMode);
extern int TouchButton_GetPalette(const TouchButton *button, int id);

void Dialog_Draw(void)
{
    int palette;

    if (G_0238e028.stringId < 0) {
        return;
    }
    if (G_0238e028.type == DIALOG_TYPE_YES_NO) {
        OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BUTTONS,
                              G_0238e028.x, G_0238e028.y);
        if (G_0238e028.y <= DIALOG_LABELS_VISIBLE_Y) {
            FUN_023210c8(&G_0238e028.yesLabel, 0, G_0238e028.y, 0, 0);
        }
        if (G_0238e028.y <= DIALOG_LABELS_VISIBLE_Y) {
            FUN_023210c8(&G_0238e028.noLabel, 0, G_0238e028.y, 0, 0);
        }
        palette = TouchButton_GetPalette(&G_0238e028.button, 1);
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_YES,
                                         0, G_0238e028.y, palette);
        palette = TouchButton_GetPalette(&G_0238e028.button, 0);
        OamBuffer_AddSpriteAtWithPalette(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_NO,
                                         0, G_0238e028.y, palette);
    }
    FUN_023210c8(&G_0238e028.message, 0, G_0238e028.y + G_0238e028.messageOffsetY, 0, 0);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BOX_BOTTOM,
                          0, G_0238e028.y + G_0238e028.buttonOffsetY);
    OamBuffer_AddSpriteAt(Oam_GetSubBuffer(), G_02349a1c, &G_0233b59c, DIALOG_FRAME_BOX,
                          0, G_0238e028.y + G_0238e028.messageOffsetY);
}
