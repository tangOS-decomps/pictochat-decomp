// decomp: module=unk_autoload_0 addr=0x02321634 name=TextSprite_CreateFromString
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/string_table.h"

void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(canvas, sprite, messages, StringTable_GetMessageId(stringId), stringId, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
