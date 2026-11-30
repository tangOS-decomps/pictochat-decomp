// decomp: module=unk_autoload_0 addr=0x02321684 name=TextSprite_SetString
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/string_table.h"

void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(sprite->canvas, sprite, messages, (u16)StringTable_GetMessageId(stringId), stringId, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
