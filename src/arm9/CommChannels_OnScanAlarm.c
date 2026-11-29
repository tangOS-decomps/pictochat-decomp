// decomp: module=unk_autoload_0 addr=0x02329e38 name=CommChannels_OnScanAlarm
#include "include/comm_state.h"

int CommChannels_EndScan(void);

void CommChannels_OnScanAlarm(void *arg)
{
    if (G_023bd60c.unk_14 == 0) {
        CommChannels_EndScan();
    }
}
