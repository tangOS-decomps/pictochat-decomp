// decomp: module=unk_autoload_0 addr=0x0232d050 name=WM_EndMP
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WM_EndMP(WMCallbackFunc callback)
{
    int result;
    WMArm9Buf *p = WMi_GetSystemWork();

    result = WMi_CheckStateEx(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 0)
        return WM_ERRCODE_ILLEGAL_STATE;
    WMi_SetCallbackTable(WM_APIID_END_MP, callback);
    result = WMi_SendCommand(WM_APIID_END_MP, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
