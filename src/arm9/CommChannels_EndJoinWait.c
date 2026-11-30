#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"

// Stops waiting to join a JOIN_LATER host, then ends the scan.

void CommChannels_EndJoinWait(void)
{
    G_023bd60c.joinWaitEnded = 1;
    OS_CancelAlarm(&G_023bd60c.joinAlarm);
    CommChannels_EndScan();
}
