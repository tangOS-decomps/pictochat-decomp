// decomp: module=unk_autoload_0 addr=0x0232c998 name=WM_GetMPReceiveBufferSize
#pragma thumb on
#include "include/wm_work.h"
#include "include/nitro/os/cache.h"
#include "include/nitro/wm/wm.h"

int WM_GetMPReceiveBufferSize(void)
{
    int mtu;
    int isParent;
    WMArm9Buf *p = WMi_GetSystemWork();

    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD) != WM_ERRCODE_SUCCESS)
        return 0;
    DC_InvalidateRange(&p->status->mp_flag, 4);
    if (p->status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&p->status->aid, 2);
    isParent = (p->status->aid == 0) ? 1 : 0;
    DC_InvalidateRange(&p->status->mp_maxRecvSize, 2);
    mtu = p->status->mp_maxRecvSize;
    if (isParent == 1) {
        DC_InvalidateRange(&p->status->pparam.maxEntry, 2);
        return (((mtu + 0xc) * p->status->pparam.maxEntry + 0x29) & ~0x1f) * 2;
    }
    return ((mtu + 0x51) & ~0x1f) * 2;
}
