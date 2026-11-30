// decomp: module=unk_autoload_0 addr=0x023216e0 name=TextSprite_SetText
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/name_tag_cache.h"

void TextSprite_SetText(TextSprite *sprite, const u16 *string)
{
    TextSprite_Init(sprite->canvas, sprite, sprite->messages, sprite->messageId, STRING_ID_NONE, string, FALSE, TEXT_COLOR_DEFAULT);
}
