// decomp: module=unk_autoload_0 addr=0x0232caa8 name=WMi_Initialize
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/wm/wm.h"

int WMi_Initialize(void *wmSysBuf, WMCallbackFunc callback, u16 dmaNo, u32 miscFlags)
{
    int result;
    WMArm9Buf *p;

    result = WM_Init(wmSysBuf, dmaNo);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    WMi_SetCallbackTable(WM_APIID_INITIALIZE, callback);
    WMi_RegisterExitCallback();
    p = WMi_GetSystemWork();
    result = WMi_SendCommand(WM_APIID_INITIALIZE, 4, p->WM7, p->status, p->fifo7to9, miscFlags);
    if (result != WM_ERRCODE_SUCCESS)
        return result;
    return WM_ERRCODE_OPERATING;
}
