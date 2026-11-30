// decomp: module=unk_autoload_0 addr=0x0232c4dc name=WMi_CheckInitialized
#include "include/wm_system.h"
#include "include/nitro/wm/wm.h"

int WMi_CheckInitialized(void)
{
    if (G_023bd8a0.initialized) {
        return WM_ERRCODE_SUCCESS;
    }
    return WM_ERRCODE_ILLEGAL_STATE;
}

