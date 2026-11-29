// decomp: module=unk_autoload_0 addr=0x02325278 name=Input_GetPressedOrRepeated
#include "include/repeat_timer.h"

#pragma optimize_for_size on

#define PAD_ALL_KEYS 0x2FFF


u16 Input_GetPressedOrRepeated(void)
{
    if (Input_GetTrigger(PAD_ALL_KEYS))
        return (u16)Input_GetTrigger(PAD_ALL_KEYS);
    return KeyRepeat_GetRepeated();
}
