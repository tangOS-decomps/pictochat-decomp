// decomp: module=unk_autoload_0 addr=0x02337848 name=SND_SetChannelVolume
#include "include/snd_command.h"

void SND_SetChannelVolume(u32 chBitMask, int volume, int shift)
{
    PushCommand_impl(20, chBitMask, volume, shift, 0);
}
