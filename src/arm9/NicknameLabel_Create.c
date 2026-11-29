// decomp: module=unk_autoload_0 addr=0x02320a64 name=NicknameLabel_Create
#include "include/text_sprite.h"

#pragma thumb on
#pragma optimize_for_size on

typedef struct {
    TextSprite sprite;
    s32 unk_40;
    s32 unk_44;
} NicknameLabel;

extern NicknameLabel G_0236c860;
extern TextSprite G_0236c7e0;
extern TextSprite G_0236c820;
extern u8 G_0233ba78[];         /* message table */

extern void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId);
extern void TextSprite_SetText(TextSprite *sprite, const u16 *string);
extern u16 *Owner_LoadNickname(void);
extern TextCanvas *TextCanvas_GetMain(void);

void NicknameLabel_Create(int mode)
{
    TextSprite_CreateFromString(TextCanvas_GetMain(), &G_0236c860.sprite, G_0233ba78, 0x6a);
    TextSprite_CreateFromString(TextCanvas_GetMain(), &G_0236c7e0, G_0233ba78, 0x58);
    TextSprite_CreateFromString(TextCanvas_GetMain(), &G_0236c820, G_0233ba78, 0x59);
    G_0236c860.unk_40 = 0;
    G_0236c860.unk_44 = 0;
    TextSprite_SetText(&G_0236c860.sprite, Owner_LoadNickname());
    if (mode == 2) {
        G_0236c860.unk_40 = 10;
        G_0236c860.unk_44 = 1;
    }
}
