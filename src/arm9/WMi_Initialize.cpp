//cpp
// decomp: module=unk_autoload_0 addr=0x0232caa8 name=WMi_Initialize
#pragma thumb on
#include "include/wm_work.h"

extern "C" int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags)
{
    int result;
    WMArm9Buf *p;

    result = FUN_0232c210(wmSysBuf, dmaNo);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    FUN_0232c3bc(WM_APIID_INITIALIZE, callback);
    FUN_0232c884();
    p = FUN_0232c4d0();
    result = FUN_0232c408(WM_APIID_INITIALIZE, 4, p->WM7, p->status, p->fifo7to9, miscFlags);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
