// decomp: module=unk_autoload_0 addr=0x02321d14 name=StringTable_GetMessageId
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/string_table.h"

extern const u16 G_0233ad2c[];

int StringTable_GetMessageId(int stringId)
{
    return G_0233ad2c[stringId];
}
