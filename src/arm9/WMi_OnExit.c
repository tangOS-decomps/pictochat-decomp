#include "include/game_common.h"
#include "include/nitro/os/system.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

void WMi_OnExit(void *arg)
{
    OSi_TerminateAfterExitHook();
}
