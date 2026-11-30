// decomp: module=unk_autoload_0 addr=0x02337f04 name=SNDi_InitSharedWork
// Clears the block shared with the ARM7 and flushes it out of the data cache.

#include "include/snd_command.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/snd/common/work.h"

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

