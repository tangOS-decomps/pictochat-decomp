// decomp: module=arm7 addr=0x022ce718 name=FUN_022ce718
// flags: -O4,s -noThumb
#include "include/wm_sp_arm7.h"

WMRequestSlot *FUN_022ce718(void)
{
    WMRequestSlot *result = NULL;
    u32 state = FUN_037cb520();
    WMArm7Buf *buf = wmspW.wm7buf;
    if (buf != NULL) {
        int i;
        for (i = 0; i < WM_REQUEST_SLOT_NUM; i++) {
            if (buf->requestBuf[i].apiid & WM_REQUEST_SLOT_FREE) {
                buf->requestBuf[i].apiid &= ~WM_REQUEST_SLOT_FREE;
                result = &buf->requestBuf[i];
                break;
            }
        }
    }
    FUN_037cb534(state);
    return result;
}
