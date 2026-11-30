#include "include/snd_command.h"

void SND_SetChannelVolume(u32 chBitMask, int volume, int shift)
{
    PushCommand_impl(20, chBitMask, volume, shift, 0);
}
