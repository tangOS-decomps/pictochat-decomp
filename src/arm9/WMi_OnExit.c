// decomp: module=unk_autoload_0 addr=0x0232c8b8 name=WMi_OnExit
#include "include/game_common.h"
#include "include/nitro/os/system.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

void WMi_OnExit(void *arg)
{
    OSi_TerminateAfterExitHook();
}
