#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/string_table.h"

extern const u16 G_0233ad2c[];

int StringTable_GetMessageId(int stringId)
{
    return G_0233ad2c[stringId];
}
