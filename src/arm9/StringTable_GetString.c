// decomp: module=unk_autoload_0 addr=0x02321d04 name=StringTable_GetString
#pragma optimize_for_size on
#include "include/game_common.h"

extern int G_0238dbf4;
extern const u16 *FUN_02321d20(int id, int language);

const u16 *StringTable_GetString(int id)
{
    return FUN_02321d20(id, G_0238dbf4);
}
