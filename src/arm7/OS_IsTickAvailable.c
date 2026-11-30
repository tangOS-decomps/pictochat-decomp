// flags: -O4,s -noThumb
#include "include/nitro/os/tick.h"

int OS_IsTickAvailable(void)
{
    return OSi_UseTick;
}
