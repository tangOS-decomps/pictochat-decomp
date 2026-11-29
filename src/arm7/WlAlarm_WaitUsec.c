// decomp: module=arm7 addr=0x022c3bd4 name=WlAlarm_WaitUsec
// flags: -O4,s -noThumb
// Matches only under 2.0/sp2p2..sp2p4 (the 64-bit tick conversion).
#include "include/wl_work_arm7.h"
#include "include/nitro/os/alarm.h"

// Arms the wireless alarm at work+0x634 to fire `handler` after `usec`
// microseconds and spins until the handler clears the flag it is handed.

void WlAlarm_WaitUsec(unsigned int usec, OSAlarmHandler handler)
{
    volatile int waiting = 1;

    OS_SetAlarm(&WL_WORK->alarm[1], ((OSTick)usec * 33514) / 64 / 1000, handler, (void *)&waiting);
    while (waiting != 0) {
    }
}
