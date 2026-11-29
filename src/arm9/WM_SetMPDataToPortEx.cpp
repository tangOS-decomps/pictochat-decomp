//cpp
// decomp: module=unk_autoload_0 addr=0x0232cf84 name=WM_SetMPDataToPortEx
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_SetMPDataToPortEx(WMCallbackFunc callback, void *arg, const u16 *sendData, u16 sendDataSize,
                            u16 destBitmap, u16 port, u16 prio)
{
    int result;
    u16 childBitmap = 1;
    WMStatus *status = FUN_0232c4d0()->status;

    result = FUN_0232c520(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    _ZN4CP1519InvalidateDataCacheEjj(&status->aid, 2);
    if (status->aid == 0) {
        _ZN4CP1519InvalidateDataCacheEjj(&status->child_bitmap, 2);
        childBitmap = status->child_bitmap;
        _ZN4CP1519InvalidateDataCacheEjj(&status->unk_086, 2);
    }
    if (sendData == NULL)
        return WM_ERRCODE_INVALID_PARAM;
    if (childBitmap == 0)
        return WM_ERRCODE_NO_CHILD;
    _ZN4CP1519InvalidateDataCacheEjj(&status->mp_sendBuf, 2);
    if (sendData == status->mp_sendBuf)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendDataSize > 512)
        return WM_ERRCODE_INVALID_PARAM;
    if (sendDataSize == 0)
        return WM_ERRCODE_INVALID_PARAM;

    _ZN4CP1514FlushDataCacheEjj((void *)sendData, sendDataSize);
    result = FUN_0232c408(WM_APIID_SET_MP_DATA, 7, sendData, sendDataSize, destBitmap, port, prio,
                          callback, arg);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
