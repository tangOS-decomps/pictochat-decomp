// decomp: module=unk_autoload_0 addr=0x0232b3e4 name=CommChannel_Release
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on

void CommChannel_Release(CommChannel *channel)
{
    channel->hostCount = 0;
    channel->capacity = 0;
    OS_CancelAlarms(channel->id + 0x80);
    if (CommFree_023bd5ec != NULL) {
        CommFree_023bd5ec(channel->hosts);
        CommFree_023bd5ec(channel->alarms);
    }
}
