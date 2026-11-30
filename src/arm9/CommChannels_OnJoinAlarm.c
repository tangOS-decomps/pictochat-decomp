#include "include/comm_channel.h"

void CommChannels_OnJoinAlarm(void *arg)
{
    CommChannels_EndJoinWait();
}
