// decomp: module=unk_autoload_0 addr=0x02337818 name=SND_LockChannel
#include "include/snd_command.h"

// Forwards to the PushCommand_impl dispatcher under opcode 0x1a, with the two
// trailing arguments fixed at zero.

#pragma thumb on
void SND_LockChannel(u32 chBitMask, u32 flags)
{
    PushCommand_impl(0x1a, chBitMask, flags, 0, 0);
}
