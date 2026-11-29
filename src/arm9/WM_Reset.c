// decomp: module=unk_autoload_0 addr=0x0232cae8 name=WM_Reset
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

enum { WM_APIID_RESET = 1 };

int WM_Reset(WMCallbackFunc callback)
{
    int result;

    result = WMi_CheckIdle();
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_RESET, callback);
    result = WMi_SendCommand(WM_APIID_RESET, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
