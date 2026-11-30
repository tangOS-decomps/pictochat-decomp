// decomp: module=unk_autoload_0 addr=0x02329f88 name=CommChannels_OnJoinAlarm
#include "include/comm_channel.h"

void CommChannels_OnJoinAlarm(void *arg)
{
    CommChannels_EndJoinWait();
}
