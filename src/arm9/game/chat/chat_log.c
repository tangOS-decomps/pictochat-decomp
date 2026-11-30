// flags: -O4,p
#include "include/chat_log.h"
#include "include/draw_canvas.h"
#include "include/sprite_anim.h"
#include "include/nitro/gx/g2.h"
#include "include/nitro/gx/gx_load.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/* Unwraps a ring index so entries after the head sort after the older ones. */
int ChatLog_UnwrapIndex(int index)
{
    int oldest = 0;

    if (G_0239c930.count == CHAT_LOG_FULL) {
        oldest = G_0239c930.head;
    }
    if (index < oldest) {
        index += CHAT_LOG_SLOTS;
    }
    return index;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

int ChatLog_WrapIndex(int index)
{
    while (index < 0 || index >= CHAT_LOG_SLOTS) {
        if (index >= CHAT_LOG_SLOTS) {
            index -= CHAT_LOG_SLOTS;
        } else if (index < 0) {
            index += CHAT_LOG_SLOTS;
        }
    }
    return index;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

int ChatLog_NextIndex(int index)
{
    index++;
    if (index >= CHAT_LOG_SLOTS) {
        index -= CHAT_LOG_SLOTS;
    }
    return index;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

int ChatLog_PrevIndex(int index)
{
    index--;
    if (index < 0) {
        index += CHAT_LOG_SLOTS;
    }
    return index;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

/* Converts a ring index to its position counted from the start of the log. */
int ChatLog_IndexToPosition(int index)
{
    int age = G_0239c930.head - index;

    if (age < 0) {
        age += CHAT_LOG_SLOTS;
    }
    return G_0239c930.count - age;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

BOOL ChatLog_OverlayScrolledImage(u8 *dest)
{
    int index;
    ChatLogEntry entry;
    int i;
    int slot;
    int count;

    index = G_0239c930.scroll >> 3;
    if ((G_0239c930.scroll & 3) == 0) {
        index = ChatLog_PrevIndex(index);
    }
    entry = G_0239c930.entries[index];
    if (entry.image != NULL && entry.kind != ENTRY_KIND_NONE) {
        slot = (u32)(entry.image - G_0239c930.images) >> 10;
        count = entry.bands * 2;
        for (i = 0; i < count; i++) {
            DrawCanvas_OverlayPixels(dest + i * CHAT_LOG_SLOT_BYTES,
                                     G_0239c930.images + slot * CHAT_LOG_SLOT_BYTES, CHAT_LOG_SLOT_BYTES);
            slot = ChatLog_NextIndex(slot);
        }
        return TRUE;
    }
    return FALSE;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

OamBuffer *Oam_GetMainBuffer(void);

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
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

BOOL ChatLog_StepCursor(int direction, BOOL scrollView)
{
    ChatLogEntry newer;
    ChatLogEntry older;
    BOOL atScroll = FALSE;
    int index;
    int start = G_0239c930.cursor;

    index = start;
    if (G_0239c930.scroll == start * 8) {
        atScroll = TRUE;
    }
    if (direction > 0) {
        if (G_0239c930.head == start) {
            return FALSE;
        }
        newer = G_0239c930.entries[start];
        while (newer.image == G_0239c930.entries[index].image) {
            index = ChatLog_NextIndex(index);
            G_0239c930.cursor = index;
            if (index == ChatLog_NextIndex(G_0239c930.head)) {
                G_0239c930.cursor = start;
                break;
            }
        }
    } else if (direction < 0) {
        index = ChatLog_PrevIndex(start);
        G_0239c930.cursor = index;
        older = G_0239c930.entries[index];
        while (older.image == G_0239c930.entries[index].image) {
            index = ChatLog_PrevIndex(index);
            G_0239c930.cursor = index;
            if (index == G_0239c930.head) {
                G_0239c930.cursor = start;
                break;
            }
        }
        index = G_0239c930.cursor;
        if (G_0239c930.entries[index].image == NULL) {
            G_0239c930.cursor = start;
            return FALSE;
        }
        if (index != start) {
            G_0239c930.cursor = ChatLog_NextIndex(index);
        }
    }
    if (atScroll && scrollView) {
        G_0239c930.scroll = G_0239c930.cursor * 8;
    } else if (scrollView) {
        G_0239c930.cursor = start;
    }
    return TRUE;
}
#pragma pop

#pragma push
#pragma thumb on
#pragma optimize_for_size on

#define VISIBLE_ROWS        25
#define ROW_CHAR_BYTES      0x400
#define ROW_MAP_BYTES       0x40
#define REG_BG1OFS        (*(vu32 *)0x04000014)
#define REG_BG2OFS        (*(vu32 *)0x04000018)
#define BG_VOFS_MASK        0x01ff0000

void ChatLog_LoadVisibleRows(void)
{
    u8 *images = G_0239c930.images;
    u8 *maps = G_0239c930.unk_10;
    int fine = G_0239c930.scroll & 7;
    int index = G_0239c930.scroll >> 3;
    int position = ChatLog_IndexToPosition(index);
    int row;

    for (row = 0; row < VISIBLE_ROWS; row++) {
        if (position >= 0) {
            DC_StoreRange((images + index * ROW_CHAR_BYTES), ROW_CHAR_BYTES);
            GX_LoadBG1Char(images + index * ROW_CHAR_BYTES, (24 - row) * ROW_CHAR_BYTES, ROW_CHAR_BYTES);
            DC_StoreRange((maps + index * ROW_MAP_BYTES), ROW_MAP_BYTES);
            GX_LoadBG2Scr(maps + index * ROW_MAP_BYTES, (24 - row) * ROW_MAP_BYTES, ROW_MAP_BYTES);
        } else {
            MIi_CpuClearFast(0, G2_GetBG1CharPtr() + (24 - row) * ROW_CHAR_BYTES, ROW_CHAR_BYTES);
            MIi_CpuClearFast(0, G2_GetBG2ScrPtr() + (24 - row) * ROW_MAP_BYTES, ROW_MAP_BYTES);
        }
        index = ChatLog_PrevIndex(index);
        position--;
    }
    REG_BG1OFS = ((fine + 4) << 16) & BG_VOFS_MASK;
    REG_BG2OFS = (fine << 16) & BG_VOFS_MASK;
}
#pragma pop

void ChatLog_JumpToHead(void)
{
    G_0239c930.cursor = G_0239c930.head;
    G_0239c930.unk_1c = G_0239c930.head;
}
