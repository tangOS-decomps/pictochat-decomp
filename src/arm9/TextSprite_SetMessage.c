// decomp: module=unk_autoload_0 addr=0x023216b4 name=TextSprite_SetMessage
#pragma optimize_for_size on
#include "include/text_sprite.h"

#define STRING_ID_NONE 0xFFFF
#define TEXT_COLOR_DEFAULT (-1)

extern void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId,
                            const u16 *string, BOOL allocate, int color);

void TextSprite_SetMessage(TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(sprite->canvas, sprite, messages, id, STRING_ID_NONE, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
