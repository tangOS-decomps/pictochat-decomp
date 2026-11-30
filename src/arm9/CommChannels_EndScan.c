// decomp: module=unk_autoload_0 addr=0x02329e80 name=CommChannels_EndScan
#include "include/comm_channel.h"
#include "include/nitro/os/alarm.h"

int CommChannels_EndScan(void) { G_023bd60c.phase = 1; OS_CancelAlarm(&G_023bd60c.scanAlarm); return 1; }
