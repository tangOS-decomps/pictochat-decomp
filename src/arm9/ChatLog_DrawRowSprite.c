// decomp: module=unk_autoload_0 addr=0x02326c2c name=ChatLog_DrawRowSprite
#include "include/chat_log.h"
#include "include/sprite_anim.h"

#pragma thumb on
#pragma optimize_for_size on

OamBuffer *Oam_GetMainBuffer(void);

extern u8 G_0235ed70[];
extern SpriteAnim G_0233b6e4;

void ChatLog_DrawRowSprite(int row, int index, int unused, BOOL useEntryPalette)
{
    ChatLogEntry *entry = &G_0239c930.entries[index];
    int frame;
    int palette;

    if (row == -2 || row == 0x23) {
        frame = 5;
        palette = 0;
    } else if (row == -1 || row == 0x22) {
        frame = 3;
        palette = 0;
    } else if (useEntryPalette) {
        frame = 0;
        palette = entry->kind;
    } else {
        frame = 1;
        palette = 0;
    }
    OamBuffer_AddSpriteAtWithPaletteAndPriority(Oam_GetMainBuffer(), G_0235ed70, &G_0233b6e4, frame, 0, -(row * 4), palette, 1);
}
