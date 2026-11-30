// flags: -O4,p
#include "include/wm_system.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/wm/wm.h"
#include "include/game_common.h"
#include "include/nitro/os/system.h"

#pragma push
#pragma thumb on

void WMi_RegisterExitCallback(void)
{
    G_023bd8a0.exitCallbackInfo.callback = WMi_OnExit;
    G_023bd8a0.exitCallbackInfo.arg = NULL;
    PM_InsertPreSleepCallback(&G_023bd8a8, 1000);
}
#pragma pop

void WMi_UnregisterExitCallback(void) {
    PM_DeletePreSleepCallback(&G_023bd8a8);
}

#pragma push
#pragma thumb on

void WMi_OnExit(void *arg)
{
    OSi_TerminateAfterExitHook();
}
#pragma pop
