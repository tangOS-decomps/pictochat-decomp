#include "include/snd_command.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/common/command.h"

#pragma thumb on

u32 SNDi_GetFinishedCommandTag(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->finishCommandTag, sizeof(u32));
    return G_023c34a0->finishCommandTag;
}

