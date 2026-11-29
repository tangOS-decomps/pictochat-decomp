//cpp
// decomp: module=unk_autoload_0 addr=0x023272c8 name=ChatLog_LoadVisibleRows
#include "include/chat_log.h"

#pragma thumb on
#pragma optimize_for_size on

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {

#define VISIBLE_ROWS        25
#define ROW_CHAR_BYTES      0x400
#define ROW_MAP_BYTES       0x40
#define REG_BG1OFS        (*(vu32 *)0x04000014)
#define REG_BG2OFS        (*(vu32 *)0x04000018)
#define BG_VOFS_MASK        0x01ff0000

int ChatLog_IndexToPosition(int index);
int ChatLog_PrevIndex(int index);
void FUN_02336c1c(const void *src, u32 offset, u32 size);
void FUN_02336ac8(const void *src, u32 offset, u32 size);
u8 *FUN_023366e8(void);
u8 *FUN_023364f0(void);
void FUN_0233746c(u32 value, void *dest, u32 size);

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
            CP15::FlushDataCache((u32)(images + index * ROW_CHAR_BYTES), ROW_CHAR_BYTES);
            FUN_02336c1c(images + index * ROW_CHAR_BYTES, (24 - row) * ROW_CHAR_BYTES, ROW_CHAR_BYTES);
            CP15::FlushDataCache((u32)(maps + index * ROW_MAP_BYTES), ROW_MAP_BYTES);
            FUN_02336ac8(maps + index * ROW_MAP_BYTES, (24 - row) * ROW_MAP_BYTES, ROW_MAP_BYTES);
        } else {
            FUN_0233746c(0, FUN_023366e8() + (24 - row) * ROW_CHAR_BYTES, ROW_CHAR_BYTES);
            FUN_0233746c(0, FUN_023364f0() + (24 - row) * ROW_MAP_BYTES, ROW_MAP_BYTES);
        }
        index = ChatLog_PrevIndex(index);
        position--;
    }
    REG_BG1OFS = ((fine + 4) << 16) & BG_VOFS_MASK;
    REG_BG2OFS = (fine << 16) & BG_VOFS_MASK;
}

}
