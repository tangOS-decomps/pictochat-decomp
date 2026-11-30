#include "include/os_tick.h"
#include "include/nitro/os/tick.h"

int OS_IsTickAvailable(void)
{
    return OSi_UseTick;
}
