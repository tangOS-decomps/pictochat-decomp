// decomp: module=unk_autoload_0 addr=0x02321940 name=TextCanvas_DrawMessage
#pragma optimize_for_size on
#include "include/message_table.h"
#include "include/font_access.h"
#include "include/text_canvas.h"
#include "include/nitro/mi/memory.h"
#include "include/text_sprite.h"

int TextCanvas_DrawMessage(TextCanvas *canvas, void *messages, int id, int originX, int originY,
                 int width, int height, int charNo, int scrollX, int scrollY,
                 const u16 *string, int color)
{
    int tiles = (width / 8) * (height / 8);
    u32 offset = (charNo - canvas->charBase) << 7;
    Font *fonts = Font_GetTable();
    MessageEntry *entry;
    FontAlign anchorX;
    FontAlign anchorY;
    FontTarget target;
    int textColor;

    MessageTable_GetEntry(messages, id);
    MIi_CpuClearFast(0, canvas->pixels + offset, width * height / 2);
    FontCanvas_Init(&target, (u16 *)(canvas->pixels + offset), width, height, 0, fonts);

    entry = MessageTable_GetEntry(messages, id);
    anchorX = entry->x;
    anchorX.pos -= scrollX + originX;
    anchorY = entry->y;
    anchorY.pos -= scrollY + originY;
    textColor = color;
    if (textColor == TEXT_COLOR_DEFAULT) {
        textColor = entry->color;
    }
    Font_DrawString(&fonts[entry->font], &target.canvas, anchorX, anchorY,
                 entry->spacingX, entry->spacingY, string, textColor);
    return tiles / 4;
}
