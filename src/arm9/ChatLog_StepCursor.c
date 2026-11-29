// decomp: module=unk_autoload_0 addr=0x023271c0 name=ChatLog_StepCursor
#include "include/chat_log.h"

#pragma thumb on
#pragma optimize_for_size on

int ChatLog_NextIndex(int index);
int ChatLog_PrevIndex(int index);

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
