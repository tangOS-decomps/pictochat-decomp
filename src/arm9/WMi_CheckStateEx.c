// decomp: module=unk_autoload_0 addr=0x0232c520 name=WMi_CheckStateEx
#include "include/wm_system.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

#pragma thumb on

int WMi_CheckStateEx(s32 paramNum, ...)
{
    int result;
    u16 now;
    u32 state;
    va_list args;

    result = WMi_CheckInitialized();
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    DC_InvalidateRange(&G_023bd8a0.wm9buf->status->state, 2);
    now = G_023bd8a0.wm9buf->status->state;
    result = WM_ERRCODE_ILLEGAL_STATE;
    va_start(args, paramNum);
    for (; paramNum; paramNum--) {
        state = va_arg(args, u32);
        if (state == now) {
            result = WM_ERRCODE_SUCCESS;
        }
    }
    va_end(args);
    return result;
}

