// decomp: module=unk_autoload_0 addr=0x02323d3c name=Keyboard_GetObjCharDataSize
#include "include/game_common.h"
#include "include/keyboard.h"

#pragma optimize_for_size on

#define KEYBOARD_OBJ_DATA_SIZE 0x2280

u32 Keyboard_GetObjCharDataSize(void)
{
    return KEYBOARD_OBJ_DATA_SIZE;
}
