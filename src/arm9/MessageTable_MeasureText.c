// decomp: module=unk_autoload_0 addr=0x023218cc name=MessageTable_MeasureText
#pragma optimize_for_size on
#include "include/message_table.h"

extern MessageEntry *FUN_0232dfa8(void *messages, int id);
extern Font *Font_GetTable(void);
extern int FUN_0232dec8(Font *font, const u16 *string, int spacing);
extern int FUN_0232def4(Font *font, const u16 *string, int spacing);
extern int FUN_0232df40(SpriteAnchor anchor, int width);
extern int FUN_0232df74(SpriteAnchor anchor, int height);

void MessageTable_MeasureText(void *messages, int id, int *x, int *y, int *width, int *height, const u16 *string)
{
    MessageEntry *entry = FUN_0232dfa8(messages, id);

    *width = FUN_0232dec8(&Font_GetTable()[entry->font], string, entry->spacingX);
    *height = FUN_0232def4(&Font_GetTable()[entry->font], string, entry->spacingY);
    *x = FUN_0232df40(entry->x, *width);
    *y = FUN_0232df74(entry->y, *height);
}
