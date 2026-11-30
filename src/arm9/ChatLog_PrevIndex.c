#include "include/chat_log.h"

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
