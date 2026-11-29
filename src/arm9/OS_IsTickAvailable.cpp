//cpp
// decomp: module=unk_autoload_0 addr=0x02331c5c name=OS_IsTickAvailable
#include "include/os_tick.h"

extern "C" int OS_IsTickAvailable(void)
{
    return OSi_UseTick;
}
