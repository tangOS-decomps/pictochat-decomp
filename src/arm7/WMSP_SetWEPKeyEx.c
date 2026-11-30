// decomp: module=arm7 addr=0x022d352c name=WMSP_SetWEPKeyEx
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"
#include "include/wl_request_arm7.h"

extern WlConfirm *WlReq_SetParam0207(void *buf, u16 wepKeyId);

// Request handler (API 0x27): like WMSP_SetWEPKey, then also hands the key
// index to the WL driver (parameter 0x0207). A failed request is reported
// under API 0x14 before the normal 0x27 completion still goes out.
void WMSP_SetWEPKeyEx(void *msg)
{
    u32 *req = (u32 *)msg;
    u8 buf[0x200];
    WMStatus *status = wmspW.status;
    u16 result;
    WMCallback *ind;

    status->wepMode = (u16)req[1];
    switch (status->wepMode) {
    case 0:
        status->wep_flag = FALSE;
        break;
    case 1:
    case 2:
    case 3:
        status->wep_flag = TRUE;
        break;
    default:
        status->wep_flag = FALSE;
        break;
    }

    if (status->wep_flag == TRUE) {
        FUN_037cb8b4((void *)req[2], status->wepKey, WM_SIZE_WEPKEY);
    } else {
        FUN_037cb820(status->wepKey, 0, WM_SIZE_WEPKEY);
    }

    status->wepKeyId = (u16)req[3];
    result = WlReq_SetParam0207(buf, status->wepKeyId)->resultCode;
    if (result != 0) {
        ind = FUN_037d14bc();
        ind->apiid = 0x14;
        ind->errcode = 1;
        ind->wlCmdID = 0x207;
        ind->wlResult = result;
        FUN_037d1464(ind);
    }

    ind = FUN_037d14bc();
    ind->apiid = 0x27;
    ind->errcode = 0;
    FUN_037d1464(ind);
}
