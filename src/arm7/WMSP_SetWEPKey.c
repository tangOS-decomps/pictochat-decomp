// decomp: module=arm7 addr=0x022d3484 name=WMSP_SetWEPKey
// flags: -O4,s -noThumb
// NOTE: verify with --size 0xa8, not the nominal 0xa4 - the stated size
// excludes this function's own trailing pool word.
#include "include/wm_sp_arm7.h"

// Request handler: sets the WEP mode from the request. Modes 1..3 use a key
// (copied from the request into wepKey); mode 0 and anything out of range
// do not (wepKey is cleared). Replies with type 0x14, result 0.
void WMSP_SetWEPKey(void *msg)
{
    u32 *req = (u32 *)msg;
    WMStatus *status = wmspW.status;
    u16 *ind;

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

    ind = FUN_037d14bc();
    ind[0] = 0x14;
    ind[1] = 0;
    FUN_037d1464(ind);
}
