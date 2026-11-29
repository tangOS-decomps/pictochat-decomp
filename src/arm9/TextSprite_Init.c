// decomp: module=unk_autoload_0 addr=0x02321a6c name=TextSprite_Init
#pragma optimize_for_size on
#include "include/text_sprite.h"
#include "include/message_table.h"

#define STRING_ID_NONE 0xFFFF

extern MessageEntry *MessageTable_GetEntry(void *messages, int id);
extern const u16 *StringTable_GetString(int stringId);
extern void NNS_FndAppendListObject(TextCanvas *canvas, TextSprite *sprite);
extern void MessageTable_MeasureText(void *messages, int id, int *x, int *y, int *width, int *height, const u16 *string);
extern u32 Oam_GetObjSizeForArea(int width, int height);
extern void Oam_GetObjDimensions(u32 objSize, int *width, int *height);
extern int TextCanvas_DrawMessage(TextCanvas *canvas, void *messages, int id, int originX, int originY,
                                  int width, int height, int charNo, int scrollX, int scrollY,
                                  const u16 *string, int color);

void TextSprite_Init(TextCanvas *canvas, TextSprite *sprite, void *messages, int id, int stringId,
                  const u16 *string, BOOL allocate, int color)
{
    int cellWidth;
    int cellHeight;
    int x;
    int y;
    int width;
    int height;
    u16 placeholder[2] = { 'X', 0 };
    int col;
    int row;
    const u16 *text;
    int charNo;

    if (stringId == STRING_ID_NONE) {
        MessageEntry *entry = MessageTable_GetEntry(messages, id);
        if (entry->stringOffset != 0) {
            text = (const u16 *)((u8 *)messages + entry->stringOffset);
        } else {
            text = placeholder;
        }
    } else {
        text = StringTable_GetString(stringId);
        if (*text == 0) {
            text = placeholder;
        }
    }
    if (string != NULL) {
        text = string;
    }

    MessageTable_MeasureText(messages, id, &x, &y, &width, &height, text);
    sprite->canvas = canvas;
    sprite->messages = messages;
    sprite->stringId = stringId;
    sprite->messageId = id;
    sprite->loaded = FALSE;
    sprite->palette = MessageTable_GetEntry(messages, id)->palette;
    sprite->x = x;
    sprite->y = y;
    sprite->width = (u8)width;
    sprite->height = (u8)height;

    if (allocate) {
        NNS_FndAppendListObject(canvas, sprite);
        sprite->charNo = canvas->charBase2;
        sprite->objSize = Oam_GetObjSizeForArea(width, height);
        Oam_GetObjDimensions(sprite->objSize, &cellWidth, &cellHeight);
        sprite->cellsX = (width - 1) / cellWidth + 1;
        sprite->cellsY = (height - 1) / cellHeight + 1;
    } else {
        Oam_GetObjDimensions(sprite->objSize, &cellWidth, &cellHeight);
    }

    charNo = sprite->charNo;
    for (row = 0; row < sprite->cellsY; row++) {
        for (col = 0; col < sprite->cellsX; col++) {
            charNo += TextCanvas_DrawMessage(canvas, messages, id, cellWidth * col, cellHeight * row,
                                             cellWidth, cellHeight, charNo, x, y, text, color);
        }
    }
    if (allocate) {
        canvas->charBase2 = charNo;
    }
}
