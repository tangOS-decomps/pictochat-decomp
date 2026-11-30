// flags: -O4,p
#include "include/snd_command.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/snd.h"
#include "include/nitro/snd/common/command.h"
#include "include/nitro/snd/common/work.h"

#pragma push
#pragma thumb on

u32 SND_GetPlayerStatus(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->playerStatus, sizeof(u32));
    return G_023c34a0->playerStatus;
}
#pragma pop

#pragma push
#pragma thumb on

u32 SND_GetChannelStatus(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->channelStatus, sizeof(u16));
    return G_023c34a0->channelStatus;
}
#pragma pop

#pragma push
#pragma thumb on

u32 SNDi_GetFinishedCommandTag(void)
{
    DC_InvalidateRange((void *)&G_023c34a0->finishCommandTag, sizeof(u32));
    return G_023c34a0->finishCommandTag;
}
#pragma pop

#pragma push
// Clears the block shared with the ARM7 and flushes it out of the data cache.

#pragma thumb on

void SNDi_InitSharedWork(SNDSharedWork *work)
{
    int i;
    int j;

    work->playerStatus = 0;
    work->channelStatus = 0;
    work->captureStatus = 0;
    work->finishCommandTag = 0;

    for (i = 0; i < 16; i++) {
        work->player[i].tickCounter = 0;
        for (j = 0; j < 16; j++) {
            work->player[i].variable[j] = -1;
        }
    }
    for (i = 0; i < 16; i++) {
        work->globalVariable[i] = -1;
    }

    DC_FlushRange(work, sizeof(SNDSharedWork));
}
#pragma pop
