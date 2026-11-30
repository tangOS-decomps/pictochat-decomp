// decomp: module=unk_autoload_0 addr=0x0232cb0c name=WM_End
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WM_End(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END, callback);
    result = WMi_SendCommand(WM_APIID_END, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
