#include "include/repeat_timer.h"

#pragma optimize_for_size on

u16 KeyRepeat_GetRepeated(void)
{
    return RepeatTimer_IsDue(&KeyRepeatTimer_0239c108) ? Input_GetHeld(G_0239c108.heldKeys) : 0;
}
