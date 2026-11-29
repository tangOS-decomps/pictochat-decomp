// decomp: module=unk_autoload_0 addr=0x02321f9c name=Dialog_ShowString
#pragma optimize_for_size on
#include "include/dialog.h"

extern void Dialog_Open(int stringId, DialogType type);
extern void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId);

void Dialog_ShowString(int stringId, DialogType type)
{
    Dialog_Open(stringId, type);
    TextSprite_SetString(&G_0238e028.message, G_0233b8c4, G_0238e028.stringId);
}
