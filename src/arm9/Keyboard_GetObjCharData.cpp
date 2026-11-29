//cpp
// decomp: module=unk_autoload_0 addr=0x02323d28 name=Keyboard_GetObjCharData
#pragma optimize_for_size on
#include "include/game_common.h"

#define KEYBOARD_OBJ_DATA_SIZE 0x2280

namespace CP15 {
void FlushDataCache(u32 addr, u32 size);
}

extern "C" {
extern u8 G_02393450[KEYBOARD_OBJ_DATA_SIZE];

u8 *Keyboard_GetObjCharData(void)
{
    CP15::FlushDataCache((u32)G_02393450, KEYBOARD_OBJ_DATA_SIZE);
    return G_02393450;
}
}
