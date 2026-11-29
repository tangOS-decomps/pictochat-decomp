// decomp: module=unk_autoload_0 addr=0x02321e24 name=Dialog_InitSprites
#pragma optimize_for_size on
#include "include/dialog.h"

#define STRING_DIALOG_MESSAGE 0x50
#define STRING_YES 0x2d
#define STRING_NO 0x2e
#define MESSAGE_YES_LABEL 1
#define MESSAGE_NO_LABEL 2

extern void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId);
extern void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id);
extern void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId);

void Dialog_InitSprites(TextCanvas *canvas)
{
    TextSprite_CreateFromString(canvas, &G_0238e028.message, G_0233b8c4, STRING_DIALOG_MESSAGE);
    TextSprite_Create(canvas, &G_0238e028.yesLabel, G_0233b8c4, MESSAGE_YES_LABEL);
    TextSprite_Create(canvas, &G_0238e028.noLabel, G_0233b8c4, MESSAGE_NO_LABEL);
    TextSprite_SetString(&G_0238e028.yesLabel, G_0233b8c4, STRING_YES);
    TextSprite_SetString(&G_0238e028.noLabel, G_0233b8c4, STRING_NO);
}
