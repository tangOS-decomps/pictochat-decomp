// decomp: module=unk_autoload_0 addr=0x0232b6b0 name=CommChannel_Clear
#include "include/comm_channel.h"
#include "include/nitro/mi/memory.h"
#include "include/nitro/os/cache.h"

void CommChannel_Clear(CommChannel *channel)
{
    u32 size;

    CommChannel_CancelAlarms(channel);
    channel->hostCount = 0;
    size = channel->capacity * sizeof(CommHost);
    MIi_CpuClearFast(0, channel->hosts, size);
    DC_StoreRange(channel->hosts, channel->capacity * sizeof(CommHost));
}
