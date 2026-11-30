// decomp: module=arm7 addr=0x022d0f98 name=WMSP_SetParentParam
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

extern u16 *WlReq_SetParam0212(void *buf, u16 maxEntry);

// Request handler: copies the WMParentParam from the request into the
// status block. Refused with (7, 6) when its channel is not enabled;
// otherwise sets the WL maximum-connections parameter (0x0212) from
// maxEntry and replies (7, 1, 0x212, result) on failure, (7, 0) on success.
void WMSP_SetParentParam(void *msg)
{
    u32 *req = (u32 *)msg;
    u8 buf[0x200];
    WMStatus *status = wmspW.status;
    u16 *ind;
    u16 result;

    FUN_037cb8b4((void *)req[1], &status->pparam, sizeof(WMParentParam));
    if (((1 << status->pparam.channel) & status->enableChannel) == 0) {
        ind = FUN_037d14bc();
        ind[0] = 7;
        ind[1] = 6;
        FUN_037d1464(ind);
    } else {
        result = WlReq_SetParam0212(buf, status->pparam.maxEntry)[2];
        if (result != 0) {
            ind = FUN_037d14bc();
            ind[0] = 7;
            ind[1] = 1;
            ind[2] = 0x212;
            ind[3] = result;
            FUN_037d1464(ind);
        } else {
            ind = FUN_037d14bc();
            ind[0] = 7;
            ind[1] = 0;
            FUN_037d1464(ind);
        }
    }
}
