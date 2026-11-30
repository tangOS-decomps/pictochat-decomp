// decomp: module=unk_autoload_0 addr=0x02321664 name=TextSprite_Create
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/name_tag_cache.h"

void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(canvas, sprite, messages, id, STRING_ID_NONE, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
