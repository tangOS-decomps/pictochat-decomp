// decomp: module=unk_autoload_0 addr=0x0232cc3c name=WM_EndParent
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WM_EndParent(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_PARENT);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_END_PARENT, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
