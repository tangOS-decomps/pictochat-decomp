// decomp: module=unk_autoload_0 addr=0x023218cc name=MessageTable_MeasureText
#pragma optimize_for_size on
#include "include/message_table.h"

extern MessageEntry *MessageTable_GetEntry(void *messages, int id);
extern Font *Font_GetTable(void);
extern int Font_GetTextWidth(Font *font, const u16 *string, int spacing);
extern int Font_GetTextHeight(Font *font, const u16 *string, int spacing);
extern int Font_GetStartX(SpriteAnchor anchor, int width);
extern int Font_GetStartY(SpriteAnchor anchor, int height);

void MessageTable_MeasureText(void *messages, int id, int *x, int *y, int *width, int *height, const u16 *string)
{
    MessageEntry *entry = MessageTable_GetEntry(messages, id);

    *width = Font_GetTextWidth(&Font_GetTable()[entry->font], string, entry->spacingX);
    *height = Font_GetTextHeight(&Font_GetTable()[entry->font], string, entry->spacingY);
    *x = Font_GetStartX(entry->x, *width);
    *y = Font_GetStartY(entry->y, *height);
}
