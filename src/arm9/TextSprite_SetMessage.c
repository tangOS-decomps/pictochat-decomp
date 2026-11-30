#pragma optimize_for_size on
#include "include/text_sprite.h"

void TextSprite_SetMessage(TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(sprite->canvas, sprite, messages, id, STRING_ID_NONE, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
