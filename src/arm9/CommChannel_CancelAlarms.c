// decomp: module=unk_autoload_0 addr=0x0232b6a4 name=CommChannel_CancelAlarms
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"

void CommChannel_CancelAlarms(CommChannel *channel)
{
    OS_CancelAlarms(channel->id + COMM_ALARM_TAG_BASE);
}
