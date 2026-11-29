// decomp: module=unk_autoload_0 addr=0x02325204 name=KeyRepeat_Update
#include "include/repeat_timer.h"

#pragma optimize_for_size on


void KeyRepeat_Update(void)
{
    if (G_0239c108.heldKeys == 0 && Input_GetTrigger(G_0239c108.mask)) {
        G_0239c108.heldKeys = Input_GetTrigger(G_0239c108.mask);
        return;
    }
    if (Input_GetHeld(G_0239c108.heldKeys)) {
        Palette_StepAnimation(&KeyRepeatTimer_0239c108);
        return;
    }
    G_0239c108.timer.count = 0;
    G_0239c108.timer.fired = 0;
    G_0239c108.heldKeys = 0;
}
