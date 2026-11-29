// decomp: module=unk_autoload_0 addr=0x0232aadc name=CommLink_ArmTimer
#include "include/comm_state.h"
#include "include/nitro/os/alarm.h"
#include "include/nitro/os/tick.h"

#pragma thumb on

#define RAND_MULTIPLIER 0x5eedf715
#define RAND_INCREMENT  0x1b0cb173
#define LINK_ALARM_TICKS 0x7fd88

void CommLink_OnTimeout(void *arg);

void CommLink_ArmTimer(const WMStartParentCallback *cb)
{
    u64 now = OS_GetTick();

    G_023bd698.tickLo = now;
    G_023bd698.tickHi = now >> 32;
    G_023bd698.randSeed = G_023bd698.randSeed * RAND_MULTIPLIER + RAND_INCREMENT;
    G_023bd698.timeoutMs = 1200 + (G_023bd698.randSeed % 200) * 5;
    G_023bd698.unk_1c = 0;
    if (G_023bd698.timerArmed == 0) {
        G_023bd698.timerArmed = 1;
        OS_SetAlarm(&G_023bd6fc, LINK_ALARM_TICKS, CommLink_OnTimeout, NULL);
    }
}
