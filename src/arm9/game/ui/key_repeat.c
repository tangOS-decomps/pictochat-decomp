// flags: -O4,p
#include "include/repeat_timer.h"

#pragma push
#pragma optimize_for_size on

void KeyRepeat_Init(u16 mask)
{
    RepeatTimer_InitDefault(&KeyRepeatTimer_0239c108);
    G_0239c108.mask = mask;
    G_0239c108.heldKeys = 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

void KeyRepeat_Update(void)
{
    if (G_0239c108.heldKeys == 0 && Input_GetTrigger(G_0239c108.mask)) {
        G_0239c108.heldKeys = Input_GetTrigger(G_0239c108.mask);
        return;
    }
    if (Input_GetHeld(G_0239c108.heldKeys)) {
        RepeatTimer_Step(&KeyRepeatTimer_0239c108);
        return;
    }
    G_0239c108.timer.count = 0;
    G_0239c108.timer.fired = 0;
    G_0239c108.heldKeys = 0;
}
#pragma pop

#pragma push
#pragma optimize_for_size on

u16 KeyRepeat_GetRepeated(void)
{
    return RepeatTimer_IsDue(&KeyRepeatTimer_0239c108) ? Input_GetHeld(G_0239c108.heldKeys) : 0;
}
#pragma pop
