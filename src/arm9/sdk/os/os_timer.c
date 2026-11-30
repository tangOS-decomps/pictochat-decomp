// flags: -O4,p
#include "include/os_tick.h"
#include "include/nitro/os/tick.h"

void OSi_SetTimerReserved(int timerNum)
{
    OSi_TimerReserved |= (1 << timerNum);
}
