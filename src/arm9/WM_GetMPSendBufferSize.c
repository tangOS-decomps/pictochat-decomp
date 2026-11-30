// decomp: module=unk_autoload_0 addr=0x0232c954 name=WM_GetMPSendBufferSize
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WM_GetMPSendBufferSize(void)
{
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&p->status->mp_maxSendSize, 4);
    return (p->status->mp_maxSendSize + 0x1f) & ~0x1f;
}
