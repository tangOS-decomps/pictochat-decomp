// decomp: module=unk_autoload_0 addr=0x0232673c name=ChatLog_WrapIndex
#include "include/chat_log.h"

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
