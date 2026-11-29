// decomp: module=unk_autoload_0 addr=0x023251e8 name=KeyRepeat_Init
#include "include/repeat_timer.h"

#pragma optimize_for_size on

void KeyRepeat_Init(u16 mask)
{
    RepeatTimer_InitDefault(&KeyRepeatTimer_0239c108);
    G_0239c108.mask = mask;
    G_0239c108.heldKeys = 0;
}
