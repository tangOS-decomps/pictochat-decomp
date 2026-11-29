//cpp
// decomp: module=unk_autoload_0 addr=0x02337860 name=SND_SetupChannelPcm
#pragma thumb on
#include "include/nds/types.h"

extern "C" void PushCommand_impl(int id, u32 arg0, u32 arg1, u32 arg2, u32 arg3);

extern "C" void SND_SetupChannelPcm(int chNo, int format, const void *dataAddr, int loopMode, int loopStart,
                             int loopLen, int volume, int shift, int timer, int pan)
{
    PushCommand_impl(14, (u32)(chNo | (timer << 16)), (u32)dataAddr,
                     (u32)((volume << 24) | (shift << 22) | loopLen),
                     (u32)((loopMode << 26) | (format << 24) | (pan << 16) | loopStart));
}
