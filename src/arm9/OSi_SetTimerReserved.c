// decomp: module=unk_autoload_0 addr=0x02331be8 name=OSi_SetTimerReserved
#include "include/os_tick.h"
#include "include/nitro/os/tick.h"

void OSi_SetTimerReserved(int timerNum)
{
    OSi_TimerReserved |= (1 << timerNum);
}
