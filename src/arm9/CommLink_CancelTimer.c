// decomp: module=unk_autoload_0 addr=0x0232aabc name=CommLink_CancelTimer
#include "include/nitro/os/alarm.h"

#pragma thumb on
extern int G_023bd698[];
extern int G_023bd6fc[];
void CommLink_CancelTimer(void)
{
    if (G_023bd698[0x15] != 0) {
        OS_CancelAlarm(G_023bd6fc);
        G_023bd698[0x15] = 0;
    }
}
