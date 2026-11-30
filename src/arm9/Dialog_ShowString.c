#pragma optimize_for_size on
#include "include/dialog.h"
#include "include/text_sprite.h"

void Dialog_ShowString(int stringId, DialogType type)
{
    Dialog_Open(stringId, type);
    TextSprite_SetString(&G_0238e028.message, G_0233b8c4, G_0238e028.stringId);
}
