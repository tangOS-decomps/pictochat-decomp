// decomp: module=unk_autoload_0 addr=0x0232cd94 name=WM_Disconnect
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WM_Disconnect(WMCallbackFunc callback, u16 aid)
{
    int result;
    WMArm9Buf *p = WMi_GetSystemWork();

    result = WMi_CheckStateEx(5, WM_STATE_PARENT, WM_STATE_MP_PARENT, WM_STATE_CHILD,
                          WM_STATE_MP_CHILD, WM_STATE_DCF_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    if (p->status->state == WM_STATE_PARENT || p->status->state == WM_STATE_MP_PARENT) {
        if (aid < 1 || aid > 15)
            return WM_ERRCODE_INVALID_PARAM;
        DC_InvalidateRange(&p->status->child_bitmap, 2);
        if (!(p->status->child_bitmap & (1 << aid)))
            return WM_ERRCODE_NO_CHILD;
    } else {
        if (aid != 0)
            return WM_ERRCODE_INVALID_PARAM;
    }
    WMi_SetCallbackTable(WM_APIID_DISCONNECT, callback);
    result = WMi_SendCommand(WM_APIID_DISCONNECT, 1, 1 << aid);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
