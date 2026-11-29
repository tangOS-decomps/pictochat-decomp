// decomp: module=unk_autoload_0 addr=0x0232cbf4 name=WMi_StartParentEx
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WMi_StartParentEx(WMCallbackFunc callback, u32 powerSave)
{
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    {
        WMArm9Buf *p = WMi_GetSystemWork();
        p->myAid = 0;
        p->connectedAidBitmap = 0;
    }
    WMi_SetCallbackTable(WM_APIID_START_PARENT, callback);
    result = WMi_SendCommand(WM_APIID_START_PARENT, 1, powerSave);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
