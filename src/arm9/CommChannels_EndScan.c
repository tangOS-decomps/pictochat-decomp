// decomp: module=unk_autoload_0 addr=0x02329e80 name=CommChannels_EndScan
#include "include/nitro/os/alarm.h"

#pragma thumb on
extern int G_023bd60c[];
extern int G_023bd66c[];
int CommChannels_EndScan(void) { G_023bd60c[3] = 1; OS_CancelAlarm(G_023bd66c); return 1; }
