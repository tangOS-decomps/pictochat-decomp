//cpp
// decomp: module=unk_autoload_0 addr=0x0232d050 name=WM_EndMP
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WM_EndMP(WMCallbackFunc callback)
{
    int result;
    WMArm9Buf *p = FUN_0232c4d0();

    result = FUN_0232c520(2, WM_STATE_MP_PARENT, WM_STATE_MP_CHILD);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    _ZN4CP1519InvalidateDataCacheEjj(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 0)
        return WM_ERRCODE_ILLEGAL_STATE;
    FUN_0232c3bc(WM_APIID_END_MP, callback);
    result = FUN_0232c408(WM_APIID_END_MP, 0);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
