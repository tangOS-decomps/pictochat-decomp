// flags: -O4,p
#include "include/repeat_timer.h"

#pragma push
#pragma optimize_for_size on

#define PAD_ALL_KEYS 0x2FFF

u16 Input_GetPressedOrRepeated(void)
{
    if (Input_GetTrigger(PAD_ALL_KEYS))
        return (u16)Input_GetTrigger(PAD_ALL_KEYS);
    return KeyRepeat_GetRepeated();
}
#pragma pop
