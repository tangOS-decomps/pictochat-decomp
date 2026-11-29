// decomp: module=unk_autoload_0 addr=0x02321fbc name=Dialog_ShowText
#pragma optimize_for_size on
#include "include/dialog.h"

extern void Dialog_Open(int stringId, DialogType type);
extern void TextSprite_SetText(TextSprite *sprite, const u16 *string);

void Dialog_ShowText(int stringId, DialogType type, const u16 *text)
{
    Dialog_Open(stringId, type);
    TextSprite_SetText(&G_0238e028.message, text);
}
