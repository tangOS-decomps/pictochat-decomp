// decomp: module=unk_autoload_0 addr=0x02326bac name=ChatLog_OverlayScrolledImage
#include "include/chat_log.h"
#include "include/draw_canvas.h"

#pragma thumb on
#pragma optimize_for_size on

int ChatLog_PrevIndex(int index);
int ChatLog_NextIndex(int index);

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
