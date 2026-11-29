// decomp: module=unk_autoload_0 addr=0x0232ca20 name=WM_GetAllowedChannel
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

// Bitmap of the channels this console may use, as left in shared memory by
// the system. 0x8000 means WM has not been initialised yet.
#define HW_WM_CHANNEL_BUF 0x02fffcfa
#define WM_GET_ALLOWED_CHANNEL_BEFORE_INIT 0x8000

u16 WM_GetAllowedChannel(void)
{
    if (WMi_CheckInitialized() != WM_ERRCODE_SUCCESS)
        return WM_GET_ALLOWED_CHANNEL_BEFORE_INIT;
    return *(u16 *)HW_WM_CHANNEL_BUF;
}
