// decomp: module=unk_autoload_0 addr=0x02329f90 name=CommChannels_EndJoinWait
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

// Stops waiting to join a JOIN_LATER host, then ends the scan.

#pragma thumb on
extern int CommChannels_EndScan(void);
void CommChannels_EndJoinWait(void)
{
    G_023bd60c.joinWaitEnded = 1;
    OS_CancelAlarm(&G_023bd60c.joinAlarm);
    CommChannels_EndScan();
}
