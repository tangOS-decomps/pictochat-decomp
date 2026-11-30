// decomp: module=unk_autoload_0 addr=0x02331bfc name=OSi_UnsetTimerReserved
#include "include/os_tick.h"
#include "include/nitro/os/tick.h"

void OSi_UnsetTimerReserved(int timerNum)
{
    OSi_TimerReserved &= ~(1 << timerNum);
}
