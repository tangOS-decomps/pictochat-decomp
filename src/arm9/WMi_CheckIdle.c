// decomp: module=unk_autoload_0 addr=0x0232c4f0 name=WMi_CheckIdle
#include "include/wm_system.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int WMi_CheckIdle(void)
{
    int result;

    result = WMi_CheckInitialized();
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&G_023bd8a0.wm9buf->status->state, 2);
    if (G_023bd8a0.wm9buf->status->state <= WM_STATE_STOP) {
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    return WM_ERRCODE_SUCCESS;
}

