// decomp: module=unk_autoload_0 addr=0x023221b0 name=Dialog_RefreshLabels
#pragma optimize_for_size on
#include "include/dialog.h"

#define STRING_YES 0x2d
#define STRING_NO 0x2e

extern void TextSprite_SetString(TextSprite *sprite, void *messages, int stringId);

void Dialog_RefreshLabels(void)
{
    TextSprite_SetString(&G_0238e028.yesLabel, G_0233b8c4, STRING_YES);
    TextSprite_SetString(&G_0238e028.noLabel, G_0233b8c4, STRING_NO);
}
