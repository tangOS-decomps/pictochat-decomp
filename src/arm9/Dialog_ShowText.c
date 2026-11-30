// decomp: module=unk_autoload_0 addr=0x02321fbc name=Dialog_ShowText
#pragma optimize_for_size on
#include "include/dialog.h"
#include "include/name_tag_cache.h"
#include "include/text_sprite.h"

void Dialog_ShowText(int stringId, DialogType type, const u16 *text)
{
    Dialog_Open(stringId, type);
    TextSprite_SetText(&G_0238e028.message, text);
}
