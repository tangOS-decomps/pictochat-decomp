// decomp: module=itcm addr=0x01ff824c name=Power_TryForceOff
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"

int Power_TryForceOff(void)
{
    if (PM_SendUtilityCommandAsync(0x15, 0, NULL, NULL, NULL) == PM_RESULT_SUCCESS) {
        OS_DisableInterrupts();
        for (;;) {}
    }
    return 1;
}
