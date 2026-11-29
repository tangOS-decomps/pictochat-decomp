//cpp
// decomp: module=unk_autoload_0 addr=0x0232cbf4 name=WMi_StartParentEx
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WMi_StartParentEx(WMCallbackFunc callback, u32 powerSave)
{
    int result;

    result = FUN_0232c520(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    {
        WMArm9Buf *p = FUN_0232c4d0();
        p->myAid = 0;
        p->connectedAidBitmap = 0;
    }
    FUN_0232c3bc(WM_APIID_START_PARENT, callback);
    result = FUN_0232c408(WM_APIID_START_PARENT, 1, powerSave);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
