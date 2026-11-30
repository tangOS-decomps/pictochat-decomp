#include "include/comm_channel.h"

void CommChannels_OnScanAlarm(void *arg)
{
    if (G_023bd60c.unk_14 == 0) {
        CommChannels_EndScan();
    }
}
