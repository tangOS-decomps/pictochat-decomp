#include "include/wm_system.h"
#include "include/nitro/spi/pm.h"

void WMi_UnregisterExitCallback(void) {
    PM_DeletePreSleepCallback(&G_023bd8a8);
}
