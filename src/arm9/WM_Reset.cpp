//cpp
// decomp: module=unk_autoload_0 addr=0x0232cae8 name=WM_Reset
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WMi_CheckIdle(void);

enum { WM_APIID_RESET = 1 };

extern "C" int WM_Reset(WMCallbackFunc callback)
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
