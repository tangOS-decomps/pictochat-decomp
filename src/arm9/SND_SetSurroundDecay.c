// decomp: module=unk_autoload_0 addr=0x0233791c name=SND_SetSurroundDecay
#include "include/snd_command.h"

#pragma thumb on
void SND_SetSurroundDecay(int decay)
{
    PushCommand_impl(22, decay, 0, 0, 0);
}
