// decomp: module=unk_autoload_0 addr=0x023393e0 name=PM_ForceToPowerOff
// Keeps trying to power off until the ARM7 accepts.

#include "include/pm.h"
#include "include/nitro/spi/pm.h"

#pragma thumb on

u32 PM_ForceToPowerOff(void)
{
    while (PMi_ForceToPowerOff() != PM_RESULT_SUCCESS) {
    }
    return PM_RESULT_SUCCESS;
}
