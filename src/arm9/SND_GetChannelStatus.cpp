//cpp
// decomp: module=unk_autoload_0 addr=0x02337ed0 name=SND_GetChannelStatus
#include "include/snd_command.h"

#pragma thumb on

extern "C" {

u32 SND_GetChannelStatus(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->channelStatus, sizeof(u16));
    return G_023c34a0->channelStatus;
}

}
