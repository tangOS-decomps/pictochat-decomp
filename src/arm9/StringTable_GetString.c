// decomp: module=unk_autoload_0 addr=0x02321d04 name=StringTable_GetString
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/string_table.h"

const u16 *StringTable_GetString(int id)
{
    return StringTable_GetStringForLanguage(id, G_0238dbf4);
}
