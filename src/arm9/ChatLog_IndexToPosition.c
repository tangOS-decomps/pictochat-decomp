// decomp: module=unk_autoload_0 addr=0x02326780 name=ChatLog_IndexToPosition
#include "include/chat_log.h"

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
