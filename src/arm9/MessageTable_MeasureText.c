// decomp: module=unk_autoload_0 addr=0x023218cc name=MessageTable_MeasureText
#pragma optimize_for_size on
#include "include/message_table.h"
#include "include/font_access.h"

// Size of string as message id would draw it, and the top-left corner its anchors give.
void MessageTable_MeasureText(MessageTable *messages, int id, int *x, int *y, int *width, int *height, const u16 *string)
{
    MessageEntry *entry = MessageTable_GetEntry(messages, id);

    *width = Font_GetTextWidth(&Font_GetTable()[entry->font], string, entry->spacingX);
    *height = Font_GetTextHeight(&Font_GetTable()[entry->font], string, entry->spacingY);
    *x = Font_GetStartX(entry->x, *width);
    *y = Font_GetStartY(entry->y, *height);
}
