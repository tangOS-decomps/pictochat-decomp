// decomp: module=unk_autoload_0 addr=0x0232c884 name=WMi_RegisterExitCallback
#include "include/wm_system.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

void WMi_RegisterExitCallback(void)
{
    G_023bd8a0.exitCallbackInfo.callback = WMi_OnExit;
    G_023bd8a0.exitCallbackInfo.arg = NULL;
    PM_InsertPreSleepCallback(&G_023bd8a8, 1000);
}
