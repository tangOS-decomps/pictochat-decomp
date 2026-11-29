// decomp: module=unk_autoload_0 addr=0x02321634 name=TextSprite_CreateFromString
#pragma optimize_for_size on
#include "include/text_sprite.h"

#define STRING_ID_NONE 0xFFFF
#define TEXT_COLOR_DEFAULT (-1)

extern void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId,
                            const u16 *string, BOOL allocate, int color);
extern int StringTable_GetMessageId(int stringId);

void TextSprite_CreateFromString(TextCanvas *canvas, TextSprite *sprite, void *messages, int stringId)
{
    TextSprite_Init(canvas, sprite, messages, StringTable_GetMessageId(stringId), stringId, NULL, TRUE, TEXT_COLOR_DEFAULT);
}
