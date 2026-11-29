// decomp: module=unk_autoload_0 addr=0x02321684 name=TextSprite_SetString
#pragma optimize_for_size on
#include "include/text_sprite.h"

#define STRING_ID_NONE 0xFFFF
#define TEXT_COLOR_DEFAULT (-1)

extern void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId,
                            const u16 *string, BOOL allocate, int color);
extern int StringTable_GetMessageId(int stringId);

void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(sprite->canvas, sprite, messages, (u16)StringTable_GetMessageId(stringId), stringId, NULL, FALSE, TEXT_COLOR_DEFAULT);
}
