// decomp: module=unk_autoload_0 addr=0x02337860 name=SND_SetupChannelPcm
#include "include/snd_command.h"

#pragma thumb on

void SND_SetupChannelPcm(int chNo, int format, const void *dataAddr, int loop, int loopStart,
                         int dataLen, int volume, int shift, int timer, int pan)
{
    PushCommand_impl(14, (u32)(chNo | (timer << 16)), (u32)dataAddr,
                     (u32)((volume << 24) | (shift << 22) | dataLen),
                     (u32)((loop << 26) | (format << 24) | (pan << 16) | loopStart));
}
