// decomp: module=unk_autoload_0 addr=0x0232c8a8 name=WMi_UnregisterExitCallback
#include "include/wm_system.h"
#include "include/nitro/spi/pm.h"

void WMi_UnregisterExitCallback(void) {
    PM_DeletePreSleepCallback(&G_023bd8a8);
}
