// decomp: module=unk_autoload_0 addr=0x02326718 name=ChatLog_UnwrapIndex
#include "include/chat_log.h"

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
