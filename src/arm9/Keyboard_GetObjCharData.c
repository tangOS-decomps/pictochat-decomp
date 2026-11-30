// decomp: module=unk_autoload_0 addr=0x02323d28 name=Keyboard_GetObjCharData
#pragma optimize_for_size on
#include "include/game_common.h"
#include "include/nitro/os/cache.h"
#include "include/keyboard.h"

#define KEYBOARD_OBJ_DATA_SIZE 0x2280

extern u8 G_02393450[KEYBOARD_OBJ_DATA_SIZE];

u8 *Keyboard_GetObjCharData(void)
{
    DC_StoreRange(G_02393450, KEYBOARD_OBJ_DATA_SIZE);
    return G_02393450;
}
