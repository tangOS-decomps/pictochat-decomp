// decomp: module=unk_autoload_0 addr=0x02325278 name=FUN_02325278
#include "include/repeat_timer.h"

#pragma optimize_for_size on

#define PAD_ALL_KEYS 0x2FFF


u16 FUN_02325278(void)
{
    if (Input_GetTrigger(PAD_ALL_KEYS))
        return (u16)Input_GetTrigger(PAD_ALL_KEYS);
    return KeyRepeat_GetRepeated();
}
