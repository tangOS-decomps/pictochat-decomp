// decomp: module=itcm addr=0x01ff824c name=Power_TryForceOff
#include "include/nitro/os/interrupt.h"
#include "include/nitro/spi/pm.h"

extern int PM_SendUtilityCommandAsync(int, int, int, int, int); /* PM utility command send, busy -> 1 */
extern void OS_DisableInterrupts(void);

int Power_TryForceOff(void)
{
    int zero = 0;

    if (PM_SendUtilityCommandAsync(0x15, zero, zero, zero, zero) == 0) {
        OS_DisableInterrupts();
        for (;;) {}
    }
    return 1;
}
