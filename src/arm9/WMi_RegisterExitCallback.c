// decomp: module=unk_autoload_0 addr=0x0232c884 name=WMi_RegisterExitCallback
#include "include/wm_system.h"
#include "include/nitro/spi/pm.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

extern u8 G_023bd8a8[];         /* the same block from +8, as the callee sees it */

void WMi_OnExit(void);

void WMi_RegisterExitCallback(void)
{
    G_023bd8a0.unk_8 = WMi_OnExit;
    G_023bd8a0.unk_c = 0;
    PM_InsertPreSleepCallback(G_023bd8a8, 1000);
}
