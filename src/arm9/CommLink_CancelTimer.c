// decomp: module=unk_autoload_0 addr=0x0232aabc name=CommLink_CancelTimer
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"

#pragma thumb on
void CommLink_CancelTimer(void)
{
    if (G_023bd698.timerArmed != 0) {
        OS_CancelAlarm(&G_023bd6fc);
        G_023bd698.timerArmed = 0;
    }
}
