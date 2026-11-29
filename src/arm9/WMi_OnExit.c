// decomp: module=unk_autoload_0 addr=0x0232c8b8 name=WMi_OnExit
#include "include/game_common.h"

#pragma thumb on

void OSi_TerminateAfterExitHook(void);

void WMi_OnExit(void *arg)
{
    OSi_TerminateAfterExitHook();
}
