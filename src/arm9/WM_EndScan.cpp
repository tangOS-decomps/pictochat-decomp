//cpp
// decomp: module=unk_autoload_0 addr=0x0232cce8 name=WM_EndScan
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_EndScan(WMCallbackFunc callback)
{
    int result;

    result = FUN_0232c520(1, WM_STATE_SCAN);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    FUN_0232c3bc(WM_APIID_END_SCAN, callback);
    result = FUN_0232c408(WM_APIID_END_SCAN, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
