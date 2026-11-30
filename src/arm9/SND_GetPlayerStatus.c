// decomp: module=unk_autoload_0 addr=0x02337eb4 name=SND_GetPlayerStatus
#include "include/snd_command.h"
#include "include/nitro/os/cache.h"

#pragma thumb on

u32 SND_GetPlayerStatus(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->playerStatus, sizeof(u32));
    return G_023c34a0->playerStatus;
}

