// decomp: module=unk_autoload_0 addr=0x02321940 name=TextCanvas_DrawMessage
#pragma optimize_for_size on
#include "include/message_table.h"
#include "include/text_canvas.h"

#define TEXT_COLOR_DEFAULT (-1)

typedef struct {
    u8 unk_0[0x10];
} GlyphTarget;

extern Font *Font_GetTable(void);
extern MessageEntry *MessageTable_GetEntry(void *messages, int id);
extern void MIi_CpuClearFast(u32 value, void *dest, u32 size);
extern void FontCanvas_Init(GlyphTarget *target, u8 *pixels, u16 width, u16 height, int unk, Font *fonts);
extern void Font_DrawString(Font *font, GlyphTarget *target, SpriteAnchor x, SpriteAnchor y,
                         int spacingX, int spacingY, const u16 *string, int color);

int TextCanvas_DrawMessage(TextCanvas *canvas, void *messages, int id, int originX, int originY,
                 int width, int height, int charNo, int scrollX, int scrollY,
                 const u16 *string, int color)
{
    int tiles = (width / 8) * (height / 8);
    u32 offset = (charNo - canvas->charBase) << 7;
    Font *fonts = Font_GetTable();
    MessageEntry *entry;
    SpriteAnchor anchorX;
    SpriteAnchor anchorY;
    GlyphTarget target;
    int textColor;

    MessageTable_GetEntry(messages, id);
    MIi_CpuClearFast(0, canvas->pixels + offset, width * height / 2);
    FontCanvas_Init(&target, canvas->pixels + offset, width, height, 0, fonts);

    entry = MessageTable_GetEntry(messages, id);
    anchorX = entry->x;
    anchorX.offset -= scrollX + originX;
    anchorY = entry->y;
    anchorY.offset -= scrollY + originY;
    textColor = color;
    if (textColor == TEXT_COLOR_DEFAULT) {
        textColor = entry->color;
    }
    Font_DrawString(&fonts[entry->font], &target, anchorX, anchorY,
                 entry->spacingX, entry->spacingY, string, textColor);
    return tiles / 4;
}
