// decomp: module=unk_autoload_0 addr=0x0232cce8 name=WM_EndScan
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WM_EndScan(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_SCAN);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_END_SCAN, callback);
    result = WMi_SendCommand(WM_APIID_END_SCAN, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
