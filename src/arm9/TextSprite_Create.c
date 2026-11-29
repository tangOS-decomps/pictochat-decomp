// decomp: module=unk_autoload_0 addr=0x02321664 name=TextSprite_Create
#pragma optimize_for_size on
#include "include/text_sprite.h"

#define STRING_ID_NONE 0xFFFF
#define TEXT_COLOR_DEFAULT (-1)

extern void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId,
                            const u16 *string, BOOL allocate, int color);

void TextSprite_Create(TextCanvas *canvas, TextSprite *sprite, void *messages, int id)
{
    TextSprite_Init(canvas, sprite, messages, id, STRING_ID_NONE, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
