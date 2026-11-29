// decomp: module=unk_autoload_0 addr=0x02326764 name=ChatLog_NextIndex
#include "include/chat_log.h"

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
